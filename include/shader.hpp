#pragma once

#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <string>

struct Shader
{
    unsigned int id;

    Shader(const std::string& vertex_path, std::string& fragment_path);
    ~Shader();
    int compile_shader(const char* src, GLenum shader_type);
};
