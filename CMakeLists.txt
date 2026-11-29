cmake_minimum_required(VERSION 4.3.4)

project(3dvicab
    VERSION 0.1.0
    LANGUAGES C CXX
)

include(CheckIPOSupported)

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

target_compile_options(${PROJECT_NAME} PRIVATE
                                      -Wall
                                      -Wextra
                                      -Wpedantic
)

target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3-static glad OpenGL::GL)
