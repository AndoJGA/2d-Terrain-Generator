#include "Renderer.h"
#include "HeightMap.h"
#include <GL/freeglut.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <filesystem>

// Dear ImGui includes
#include "imgui.h"
#include "imgui_impl_glut.h"
#include "imgui_impl_opengl2.h"

namespace fs = std::filesystem;

namespace
{
    HeightMap* g_terrain = nullptr;
    TerrainConfig g_config;

    float camX = 0.0f;
    float camY = 0.0f;
    float camZoom = 1.0f;

    float g_viewW = 0.0f;
    float g_viewH = 0.0f;

    std::vector<float> g_vertexData;
    std::vector<float> g_colorData;
    int g_vertexCount = 0;

    void heightToColor(double e, ColorPreset preset, float& r, float& g, float& b)
    {
        switch (preset)
        {
            case PRESET_DESERT:
                if (e < 0.35)      { r = 0.15f; g = 0.45f; b = 0.65f; } // Oasis
                else if (e < 0.65) { r = 0.85f; g = 0.70f; b = 0.40f; } // Sand
                else               { r = 0.65f; g = 0.40f; b = 0.20f; } // Canyon Rock
                break;

            case PRESET_VOLCANIC:
                if (e < 0.30)      { r = 0.90f; g = 0.20f; b = 0.00f; } // Lava
                else if (e < 0.70) { r = 0.15f; g = 0.15f; b = 0.15f; } // Ash/Obsidian
                else               { r = 0.35f; g = 0.35f; b = 0.35f; } // Volcanic Peak
                break;

            case PRESET_ALPS:
                if (e < 0.40)      { r = 0.10f; g = 0.30f; b = 0.50f; } // Alpine Lake
                else if (e < 0.70) { r = 0.20f; g = 0.50f; b = 0.25f; } // Dark Pine Forest
                else               { r = 0.95f; g = 0.95f; b = 0.98f; } // Snow
                break;

            case PRESET_ALIEN:
                if (e < 0.35)      { r = 0.50f; g = 0.00f; b = 0.50f; } // Purple Water
                else if (e < 0.65) { r = 0.00f; g = 0.80f; b = 0.60f; } // Cyan Vegetation
                else               { r = 0.90f; g = 0.20f; b = 0.50f; } // Magenta Peaks
                break;

            case PRESET_DEFAULT:
            default:
                if (e < 0.35)      { r = 0.10f; g = 0.20f; b = 0.55f; } // Deep Water
                else if (e < 0.45) { r = 0.90f; g = 0.85f; b = 0.60f; } // Sand
                else if (e < 0.75) { r = 0.25f; g = 0.55f; b = 0.20f; } // Grass
                else               { r = 0.90f; g = 0.90f; b = 0.90f; } // Snow
                break;
        }
    }

    void rebuildMesh()
    {
        if (!g_terrain) return;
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
                heightToColor(e, g_config.preset, r, g, b);

                float fx = (float)x, fy = (float)y;

                float quadVerts[4][2] = {
                    { fx, fy }, { fx + 1.0f, fy },
                    { fx + 1.0f, fy + 1.0f }, { fx, fy + 1.0f }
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

    void updateTerrainData()
    {
        if (g_terrain) delete g_terrain;
        g_terrain = new HeightMap(g_config);
        rebuildMesh();
    }

    void display()
    {
        int winWidth = glutGet(GLUT_WINDOW_WIDTH);
        int winHeight = glutGet(GLUT_WINDOW_HEIGHT);

        if (winWidth <= 0 || winHeight <= 0) return;

        ImGuiIO& io = ImGui::GetIO();
        io.DisplaySize = ImVec2((float)winWidth, (float)winHeight);

        // 1. Start the ImGui frame
        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplGLUT_NewFrame();
        ImGui::NewFrame();

        // 2. Build ImGui Controls Window
        ImGui::Begin("Terrain Control Panel");

        if (ImGui::Button("Random Seed")) {
            g_config.seed = std::random_device{}();
            updateTerrainData();
        }
        ImGui::SameLine();
        if (ImGui::InputInt("Seed", (int*)&g_config.seed)) {
            updateTerrainData();
        }

        if (ImGui::SliderFloat("Land Bias", (float*)&g_config.landBias, -0.4f, 0.4f)) {
            updateTerrainData();
        }

        if (ImGui::SliderInt("Octaves", &g_config.octaves, 1, 10)) {
            updateTerrainData();
        }

        if (ImGui::Checkbox("Island Falloff", &g_config.useIslandFalloff)) {
            updateTerrainData();
        }

        const char* presets[] = { "Default", "Desert", "Volcanic", "Alps", "Alien" };
        if (ImGui::Combo("Preset", (int*)&g_config.preset, presets, IM_ARRAYSIZE(presets))) {
            rebuildMesh();
        }

        ImGui::Separator();

        static char filename[64] = "terrain.ppm";
        ImGui::InputText("File", filename, 64);

        if (ImGui::Button("Save PPM")) {
            fs::create_directories("saves");
            std::string savePath = std::string("saves/") + filename;

            PerlinNoise pn(g_config.seed);
            pn.saveToPPM(savePath, g_config.width, g_config.height, g_config.scale);
        }
        ImGui::SameLine();
        if (ImGui::Button("Load PPM")) {
            std::string loadPath = (fs::path("saves") / filename).string();
            
            std::vector<double> ppmData;
            int w, h;
            if (loadFromPPM(filename, ppmData, w, h)) {
                g_config.width = w;
                g_config.height = h;
                delete g_terrain;
                g_terrain = new HeightMap(w, h, ppmData);
                rebuildMesh();
            }
        }

        ImGui::End();

        // 3. Render terrain using standard OpenGL calls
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

        // 4. End ImGui Frame and Submit Render Commands
        ImGui::Render();
        ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());

        glutSwapBuffers();
    }

    void reshape(int w, int h)
    {
        glViewport(0, 0, w, h);

        if (w > 0 && h > 0) {
            ImGuiIO& io = ImGui::GetIO();
            io.DisplaySize = ImVec2((float)w, (float)h);
        }

        if (!g_terrain) return;

        float windowAspect = (float)w / (float)h;
        float terrainW = (float)g_terrain->getWidth();
        float terrainH = (float)g_terrain->getHeight();

        g_viewW = terrainW;
        g_viewH = terrainW / windowAspect;

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(0, terrainW, terrainH, 0);
        glMatrixMode(GL_MODELVIEW);
    }
} // namespace

void runRenderer(int argc, char** argv, const TerrainConfig& config)
{
    g_config = config;
    g_terrain = new HeightMap(g_config);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Terrain Generator - Interactive ImGui Suite");

    // Initialize Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplGLUT_Init();
    ImGui_ImplOpenGL2_Init();
    ImGui_ImplGLUT_InstallFuncs();

    rebuildMesh();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc([]() { glutPostRedisplay(); });

    glutMainLoop();

    // ImGui Cleanup
    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplGLUT_Shutdown();
    ImGui::DestroyContext();

    delete g_terrain;
}