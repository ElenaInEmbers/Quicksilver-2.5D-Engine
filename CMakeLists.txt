cmake_minimum_required(VERSION 3.10)
project(QuicksilverEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(QuicksilverEngine
    src/main.cpp
)

add_executable(ImageStitcher
    src/imagestitcher.cpp
)

add_library(GLAD
    lib/glad/glad.c
)

target_link_libraries(QuicksilverEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/lib/glfw3.lib)
target_link_libraries(QuicksilverEngine PUBLIC GLAD)
target_include_directories(QuicksilverEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(ImageStitcher PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(GLAD PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)