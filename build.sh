#!/usr/bin/env bash

g++ -std=c++17 \
    main.cpp \
    Renderer.cpp \
    Heightmap.cpp \
    PerlinNoise.cpp \
    imgui/imgui.cpp \
    imgui/imgui_draw.cpp \
    imgui/imgui_tables.cpp \
    imgui/imgui_widgets.cpp \
    imgui/backends/imgui_impl_glut.cpp \
    imgui/backends/imgui_impl_opengl2.cpp \
    -I. \
    -Iimgui \
    -Iimgui/backends \
    -IC:/freeglut/include \
    -LC:/freeglut/lib \
    -o main.exe \
    -lstdc++fs \
    -lfreeglut \
    -lopengl32 \
    -lglu32