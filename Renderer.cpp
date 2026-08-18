#include "Renderer.h"
#include "HeightMap.h"
#include <GL/freeglut.h>
#include <iostream>


namespace
{
    HeightMap* g_terrain = nullptr;

    float camX = 0.0f;
    float camY = 0.0f;
    float camZoom = 1.0f;

    void heightToColor(double e, float& r, float& g, float& b)
    {
        if (e < 0.30) { r = 0.10f; g = 0.20f; b = 0.55f; }
        else if (e < 0.40) { r = 0.25f; g = 0.45f; b = 0.85f; }
        else if (e < 0.45) { r = 0.85f; g = 0.80f; b = 0.55f; }
        else if (e < 0.60) { r = 0.25f; g = 0.60f; b = 0.20f; }
        else if (e < 0.75) { r = 0.45f; g = 0.40f; b = 0.35f; }
        else               { r = 0.90f; g = 0.90f; b = 0.90f; }
    }

    void display()
    {
        glClear(GL_COLOR_BUFFER_BIT);
        glLoadIdentity();

        glScalef(camZoom, camZoom, 1.0f);
        glTranslatef(-camX, -camY, 0.0f);

        int w = g_terrain->getWidth();
        int h = g_terrain->getHeight();

        glBegin(GL_QUADS);
        for (int y = 0; y < h; ++y)
        {
            for (int x = 0; x < w; ++x)
            {
                double e = g_terrain->at(x, y);
                float r, g, b;
                heightToColor(e, r, g, b);
                glColor3f(r, g, b);

                float fx = (float)x;
                float fy = (float)y;
                glVertex2f(fx, fy);
                glVertex2f(fx + 1.0f, fy);
                glVertex2f(fx + 1.0f, fy + 1.0f);
                glVertex2f(fx, fy + 1.0f);
            }
        }
        glEnd();

        glutSwapBuffers();
    }

    void reshape(int w, int h)
    {
        glViewport(0, 0, w, h);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(0, g_terrain->getWidth(), g_terrain->getHeight(), 0);
        glMatrixMode(GL_MODELVIEW);
    }

    void specialKeys(int key, int, int)
    {
        float panSpeed = 2.0f / camZoom;

        if (key == GLUT_KEY_LEFT)  camX -= panSpeed;
        if (key == GLUT_KEY_RIGHT) camX += panSpeed;
        if (key == GLUT_KEY_UP)    camY -= panSpeed;
        if (key == GLUT_KEY_DOWN)  camY += panSpeed;

        glutPostRedisplay();
    }

    void keyboard(unsigned char key, int, int)
    {
        if (key == '+' || key == '=') camZoom *= 1.1f;
        if (key == '-' || key == '_') camZoom /= 1.1f;
        if (key == 27) glutLeaveMainLoop();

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

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    delete g_terrain;
    g_terrain = nullptr;
}