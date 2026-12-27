cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 20)

if (NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    if (EXISTS "$ENV{GEODE_SDK}/cmake/GeodeToolchain.cmake")
        include("$ENV{GEODE_SDK}/cmake/GeodeToolchain.cmake")
    endif()
endif()

project(OOGLMods)

add_library(${PROJECT_NAME} SHARED
    src/main.cpp
)

target_link_libraries(${PROJECT_NAME} Geode::Geode)
