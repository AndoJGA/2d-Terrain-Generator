cmake_minimum_required(VERSION 3.10)
project(example LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define executable with all C/C++ source and header files
add_executable(example
        main.cpp
        perlin.cpp
        perlin.h
        main.cpp
        perlin.cpp
        perlin.h
)

target_link_directories(example PRIVATE
        "C:/freeglut/lib"
)

# Link FreeGLUT, OpenGL, and GLU
target_link_libraries(example PRIVATE
        freeglut
        opengl32
        glu32
)

# Automatically copy freeglut.dll to the runtime output folder after build
add_custom_command(TARGET example POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "C:/freeglut/bin/freeglut.dll"
        $<TARGET_FILE_DIR:example>
        COMMENT "Copying freeglut.dll to output directory"
)