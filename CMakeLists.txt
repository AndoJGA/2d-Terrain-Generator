cmake_minimum_required(VERSION 3.10)
project(example LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(example
        main.cpp
        PerlinNoise.cpp
        PerlinNoise.h
        TerrainConfig.h
        HeightMap.cpp
        HeightMap.h
        Renderer.cpp
        Renderer.h
)

# Tell the compiler where the FreeGLUT/OpenGL headers live
target_include_directories(example PRIVATE
        "C:/freeglut/include"
)

target_link_directories(example PRIVATE
        "C:/freeglut/lib"
)

target_link_libraries(example PRIVATE
        freeglut
        opengl32
        glu32
)

add_custom_command(TARGET example POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "C:/freeglut/bin/freeglut.dll"
        $<TARGET_FILE_DIR:example>
        COMMENT "Copying freeglut.dll to output directory"
)