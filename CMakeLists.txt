cmake_minimum_required(VERSION 3.10)
project(TerrainGenerator LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)

# Set path to ImGui source root directory
set(IMGUI_DIR "C:/imgui")

add_executable(TerrainGenerator
        main.cpp
        PerlinNoise.cpp
        HeightMap.cpp
        Renderer.cpp
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${IMGUI_DIR}/backends/imgui_impl_glut.cpp
        ${IMGUI_DIR}/backends/imgui_impl_opengl2.cpp
)

target_include_directories(TerrainGenerator PRIVATE
        "C:/freeglut/include"
        ${IMGUI_DIR}
        ${IMGUI_DIR}/backends
)

target_link_directories(TerrainGenerator PRIVATE "C:/freeglut/lib")
target_link_libraries(TerrainGenerator PRIVATE freeglut opengl32 glu32)