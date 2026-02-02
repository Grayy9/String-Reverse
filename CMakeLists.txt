cmake_minimum_required(VERSION 3.16)

project(GCodeVisualizer LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 COMPONENTS Core Gui Widgets OpenGLWidgets REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(GCodeVisualizer
    main.cpp
    MainWindow.cpp MainWindow.h
    GCodeLoader.cpp GCodeLoader.h
    WorkpieceCalculator.cpp WorkpieceCalculator.h
    OGLWidget.cpp OGLWidget.h
    GCodeStructs.h
)

target_link_libraries(GCodeVisualizer PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::OpenGLWidgets
    OpenGL::GL
)