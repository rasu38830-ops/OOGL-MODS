cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 20)

project(OOGLMods)

# Подключение официального SDK
include($ENV{GEODE_SDK}/cmake/Geode.cmake)

add_geode_mod(${PROJECT_NAME}
    SOURCES src/main.cpp
)
