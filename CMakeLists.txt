cmake_minimum_required(VERSION 3.10)
project(Twodengine VERSION 0.1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED true)
set(ASSETS_BASE_PATH "${CMAKE_SOURCE_DIR}/assets")

link_directories(/opt/homebrew/lib)
include_directories(/opt/homebrew/include/SDL2)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/libs)

configure_file(TwodengineConfig.h.in TwodengineConfig.h)

# Collect all source files
file(GLOB SOURCES "./src/*.cpp")
add_executable(Twodengine ${SOURCES})

target_include_directories(Twodengine PUBLIC "${PROJECT_BINARY_DIR}")

target_link_libraries(Twodengine PRIVATE
    SDL2
    SDL2_ttf
    SDL2_image
    SDL2_mixer
    lua.5.4.7
)