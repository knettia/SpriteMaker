cmake_minimum_required(VERSION 3.22)

project(sprite-maker VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(OpenGL REQUIRED)
find_package(Qt5 REQUIRED COMPONENTS Widgets OpenGL Gui Core)

set(SOURCES "source/core/layer.cpp" "source/core/tool.cpp" "source/core/command.cpp" "source/panels/controls_panel.cpp" "source/panels/tool_options_panel.cpp" "source/panels/layers_panel.cpp" "source/tools/pencil.cpp" "source/commands/draw_pixel.cpp" "source/canvas/controller.cpp" "source/canvas/view.cpp" "source/canvas/document.cpp")
set(HEADERS "source/core/layer.hpp" "source/core/tool.hpp" "source/core/command.hpp" "source/panels/controls_panel.hpp" "source/panels/tool_options_panel.hpp" "source/panels/layers_panel.hpp" "source/tools/pencil.hpp" "source/commands/draw_pixel.hpp" "source/canvas/controller.hpp" "source/canvas/view.hpp" "source/canvas/document.hpp")

add_executable(sprite-maker "source/app.cpp" ${SOURCES} ${HEADERS})

target_link_libraries(sprite-maker PRIVATE Qt5::Widgets Qt5::OpenGL Qt5::Gui Qt5::Core OpenGL::GL)

target_include_directories(sprite-maker PRIVATE ${CMAKE_SOURCE_DIR}/include ${CMAKE_SOURCE_DIR}/source ${Qt5Widgets_INCLUDE_DIRS})

target_compile_definitions(sprite-maker PRIVATE ${Qt5Widgets_DEFINITIONS})
