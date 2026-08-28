#include "Renderer.h"
#include "HeightMap.h"
#include <GL/freeglut.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

namespace
{
    HeightMap* g_terrain = nullptr;

    float camX = 0.0f;
    float camY = 0.0f;
    float camZoom = 1.0f;

    // Size of the visible ortho box, aspect-corrected to match the window --
    // NOT the terrain size. Recomputed every reshape.
    float g_viewW = 0.0f;
    float g_viewH = 0.0f;

    std::vector<float> g_vertexData;
    std::vector<float> g_colorData;
    int g_vertexCount = 0;

    int g_frameCount = 0;
    int g_lastFpsTime = 0;

    void heightToColor(double e, float& r, float& g, float& b)
    {
        if (e < 0.18)      { r = 0.05f; g = 0.10f; b = 0.35f; } // deep water
        else if (e < 0.28) { r = 0.10f; g = 0.20f; b = 0.55f; } // water
        else if (e < 0.35) { r = 0.20f; g = 0.40f; b = 0.75f; } // shallow water
        else if (e < 0.40) { r = 0.35f; g = 0.60f; b = 0.85f; } // shoreline
        else if (e < 0.45) { r = 0.85f; g = 0.80f; b = 0.55f; } // wet sand
        else if (e < 0.50) { r = 0.90f; g = 0.85f; b = 0.60f; } // dry sand
        else if (e < 0.60) { r = 0.45f; g = 0.70f; b = 0.30f; } // light grass
        else if (e < 0.70) { r = 0.25f; g = 0.55f; b = 0.20f; } // grass
        else if (e < 0.80) { r = 0.35f; g = 0.40f; b = 0.30f; } // forest
        else if (e < 0.90) { r = 0.50f; g = 0.45f; b = 0.40f; } // rock
        else               { r = 0.92f; g = 0.92f; b = 0.92f; } // snow
    }

    void rebuildMesh()
    {
        int w = g_terrain->getWidth();
        int h = g_terrain->getHeight();

        g_vertexData.clear();
        g_colorData.clear();
        g_vertexData.reserve(w * h * 4 * 2);
        g_colorData.reserve(w * h * 4 * 3);

        for (int y = 0; y < h; ++y)
        {
            for (int x = 0; x < w; ++x)
            {
                double e = g_terrain->at(x, y);
                float r, g, b;
                heightToColor(e, r, g, b);

                float fx = (float)x;
                float fy = (float)y;

                float quadVerts[4][2] = {
                    { fx,        fy },
                    { fx + 1.0f, fy },
                    { fx + 1.0f, fy + 1.0f },
                    { fx,        fy + 1.0f }
                };

                for (int i = 0; i < 4; ++i)
                {
                    g_vertexData.push_back(quadVerts[i][0]);
                    g_vertexData.push_back(quadVerts[i][1]);
                    g_colorData.push_back(r);
                    g_colorData.push_back(g);
                    g_colorData.push_back(b);
                }
            }
        }

        g_vertexCount = w * h * 4;
    }

    // Keeps camZoom/camX/camY inside valid ranges: never zoomed out past
    // "whole terrain visible", never panned past an edge.
    void clampCamera()
    {
        float terrainW = (float)g_terrain->getWidth();
        float terrainH = (float)g_terrain->getHeight();

        float minZoomX = g_viewW / terrainW;
        float minZoomY = g_viewH / terrainH;
        float minZoom = std::min(minZoomX, minZoomY);   // <-- was std::max
        if (camZoom < minZoom) camZoom = minZoom;

        float visibleW = g_viewW / camZoom;
        float visibleH = g_viewH / camZoom;

        float maxCamX = std::max(0.0f, terrainW - visibleW);
        float maxCamY = std::max(0.0f, terrainH - visibleH);

        camX = std::clamp(camX, 0.0f, maxCamX);
        camY = std::clamp(camY, 0.0f, maxCamY);
    }

    void updateFps()
    {
        g_frameCount++;
        int now = glutGet(GLUT_ELAPSED_TIME); // milliseconds
        int elapsed = now - g_lastFpsTime;

        if (elapsed >= 1000) // update once per second, not every frame
        {
            float fps = g_frameCount * 1000.0f / elapsed;
            std::string title = "Island Terrain - 2D Renderer | FPS: " + std::to_string((int)fps);
            glutSetWindowTitle(title.c_str());

            g_frameCount = 0;
            g_lastFpsTime = now;
        }
    }

    void display()
    {
        glClear(GL_COLOR_BUFFER_BIT);
        glLoadIdentity();

        glScalef(camZoom, camZoom, 1.0f);
        glTranslatef(-camX, -camY, 0.0f);

        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);

        glVertexPointer(2, GL_FLOAT, 0, g_vertexData.data());
        glColorPointer(3, GL_FLOAT, 0, g_colorData.data());

        glDrawArrays(GL_QUADS, 0, g_vertexCount);

        glDisableClientState(GL_VERTEX_ARRAY);
        glDisableClientState(GL_COLOR_ARRAY);

        glutSwapBuffers();

        updateFps();
    }

    void idle()
    {
        glutPostRedisplay();
    }

    void reshape(int w, int h)
    {
        glViewport(0, 0, w, h);

        float windowAspect = (float)w / (float)h;
        float terrainW = (float)g_terrain->getWidth();
        float terrainH = (float)g_terrain->getHeight();
        float terrainAspect = terrainW / terrainH;

        if (windowAspect > terrainAspect)
        {
            g_viewH = terrainH;
            g_viewW = terrainH * windowAspect;
        }
        else
        {
            g_viewW = terrainW;
            g_viewH = terrainW / windowAspect;
        }

        // Center the projection box around the terrain instead of anchoring
        // it at (0,0) -- splits any extra letterbox space evenly on both
        // sides instead of only ever growing on the right/bottom.
        float offsetX = (g_viewW - terrainW) / 2.0f;
        float offsetY = (g_viewH - terrainH) / 2.0f;

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(-offsetX, terrainW + offsetX, terrainH + offsetY, -offsetY);
        glMatrixMode(GL_MODELVIEW);

        clampCamera();
    }

    void specialKeys(int key, int, int)
    {
        float panSpeed = 2.0f / camZoom;

        if (key == GLUT_KEY_LEFT)  camX -= panSpeed;
        if (key == GLUT_KEY_RIGHT) camX += panSpeed;
        if (key == GLUT_KEY_UP)    camY -= panSpeed;
        if (key == GLUT_KEY_DOWN)  camY += panSpeed;

        clampCamera();
        glutPostRedisplay();
    }

    void keyboard(unsigned char key, int, int)
    {
        if (key == '+' || key == '=') camZoom *= 1.1f;
        if (key == '-' || key == '_') camZoom /= 1.1f;
        if (key == 27) glutLeaveMainLoop();

        clampCamera();
        glutPostRedisplay();
    }
}

void runRenderer(int argc, char** argv, const TerrainConfig& config)
{
    std::cout << "Using seed: " << config.seed << "\n";

    g_terrain = new HeightMap(config);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Island Terrain - 2D Renderer");

    glClearColor(0.05f, 0.10f, 0.35f, 1.0f);

    rebuildMesh();

    g_lastFpsTime = glutGet(GLUT_ELAPSED_TIME);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(idle);

    glutMainLoop();

    delete g_terrain;
    g_terrain = nullptr;
}