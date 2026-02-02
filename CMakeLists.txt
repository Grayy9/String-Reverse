cmake_minimum_required(VERSION 3.16)

project(GCodeVisualizer LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

find_package(Qt6 COMPONENTS Core Gui Widgets OpenGLWidgets REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(GCodeVisualizer
    src/main.cpp
    src/MainWindow.cpp
    src/GCodeLoader.cpp
    src/WorkpieceCalculator.cpp
    src/OGLWidget.cpp
    
    include/MainWindow.h
    include/GCodeLoader.h
    include/WorkpieceCalculator.h
    include/OGLWidget.h
    include/GCodeStructs.h
)

target_link_libraries(GCodeVisualizer PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::OpenGLWidgets
    OpenGL::GL
)