cmake_minimum_required(VERSION 3.16)

project(Small3DRender LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Small3DRender
    src/main.cpp
    src/image/image.cpp
    src/render/line.cpp
    src/model/model.cpp
    src/render/triangle.cpp
    src/render/renderer.cpp
)

target_include_directories(Small3DRender PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_compile_options(Small3DRender PRIVATE
    -Wall -Wextra
)
