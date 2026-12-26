cmake_minimum_required(VERSION 4.3.4)

project(3dvicab
    VERSION 0.1.0
    LANGUAGES C CXX
)

include(CheckIPOSupported)
include(FetchContent)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
       file(CREATE_LINK
       "${CMAKE_BINARY_DIR}/compile_commands.json"
       "${CMAKE_SOURCE_DIR}/compile_commands.json"
       SYMBOLIC
       )
endif()

add_executable(${PROJECT_NAME})

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)

target_sources(${PROJECT_NAME}
    PRIVATE
        src/main.cpp
        src/renderer.cpp
        src/model.cpp
        src/shader.cpp
        src/texture.cpp
        src/camera.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
)

find_package(Threads REQUIRED)
find_package(OpenGL REQUIRED)

add_library(SDL3::SDL3-static STATIC IMPORTED)
set_target_properties(SDL3::SDL3-static PROPERTIES
                                        IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/lib/libSDL3.a"
                                        INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(SDL3::SDL3-static INTERFACE
                                        Threads::Threads
                                        ${CMAKE_DL_LIBS}
                                        m
)

add_library(glad STATIC
                 src/gl.c
)

target_include_directories(glad PUBLIC
                                "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

FetchContent_Declare(
    glm
    GIT_REPOSITORY	https://github.com/g-truc/glm.git
    GIT_TAG 	b0e55baf64eba25ede586abae35516b4af34f3a7
)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glm)

FetchContent_Declare(
    assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG        v6.0.6 # Pin to a release tag
    GIT_SHALLOW    TRUE
)

set(ASSIMP_BUILD_ZLIB ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(assimp)

FetchContent_Declare(
    stb_image
    URL https://raw.githubusercontent.com/nothings/stb/master/stb_image.h
    DOWNLOAD_NO_EXTRACT TRUE
    SYSTEM # Marks fetched directory contents as SYSTEM
)
FetchContent_MakeAvailable(stb_image)

set(STB_IMAGE_IMPL "${CMAKE_CURRENT_BINARY_DIR}/stb_image_impl.c")
file(CONFIGURE
    OUTPUT "${STB_IMAGE_IMPL}"
    CONTENT "#define STB_IMAGE_IMPLEMENTATION\n#include \"stb_image.h\"\n"
    @ONLY
)

add_library(stb_image STATIC)
add_library(stb::image ALIAS stb_image)

target_sources(stb_image
    PRIVATE
        "${STB_IMAGE_IMPL}"
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS "${stb_image_SOURCE_DIR}"
        FILES "${stb_image_SOURCE_DIR}/stb_image.h"
)

set_target_properties(stb_image PROPERTIES
    SYSTEM ON
    VERIFY_INTERFACE_HEADER_SETS ON
)

target_link_libraries(stb_image PRIVATE m)

target_compile_options(${PROJECT_NAME} PRIVATE
                                      -Wall
                                      -Wextra
                                      -Wpedantic
                                      -ggdb
)

target_link_options(${PROJECT_NAME} PRIVATE -static-libgcc -static-libstdc++)   
target_link_libraries(${PROJECT_NAME} PRIVATE glm::glm glad SDL3::SDL3-static stb::image assimp::assimp)
