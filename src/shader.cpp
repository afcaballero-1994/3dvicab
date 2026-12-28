#include "shader.hpp"
#include <SDL3/SDL_log.h>
#include <fstream>
#include <glad/gl.h>
#include <sstream>

std::string read_text_file(const std::string& path) {
    std::ifstream in_file (path);
    std::stringstream buffer;

    buffer << in_file.rdbuf();

    const std::string output = buffer.str();
    in_file.close();

    return output;
}
Shader::Shader(){};
Shader::Shader(const std::string& vertex_path, const std::string& fragment_path) {
    std::string vert_src { read_text_file(vertex_path) };
    std::string frag_src { read_text_file(fragment_path) };

    GLint vert_shader = compile_shader(vert_src.c_str(), GL_VERTEX_SHADER);
    GLint frag_shader = compile_shader(frag_src.c_str(), GL_FRAGMENT_SHADER);

    if (vert_shader < 0 || frag_shader < 0)
        {
            return;
        }
    id = glCreateProgram();
    glAttachShader(id, vert_shader);
    glAttachShader(id, frag_shader);

    //look more information glGetError()
    glLinkProgram(id);

    GLint is_linked = 0;
    glGetProgramiv(id, GL_LINK_STATUS, &is_linked);

    if (is_linked == GL_FALSE)
        {
            GLint max_len { 0 };
            glGetProgramiv(id, GL_INFO_LOG_LENGTH, &max_len);

            char *info_log { new char[max_len]  };
            glGetProgramInfoLog(id, max_len, &max_len, info_log);
            SDL_LogError(SDL_LOG_CATEGORY_ERROR, "%s\n", info_log);
            glDeleteProgram(id);

            delete [] info_log;
            return;
        }

    glDetachShader(id, vert_shader);
    glDetachShader(id, frag_shader);
    glDeleteShader(vert_shader);
    glDeleteShader(frag_shader);
}

void Shader::destroy()
{
    SDL_Log("Destroying shade %d", id);
    glDeleteProgram(id);
}

int Shader::compile_shader(const char* src, GLenum shader_type)
{
    GLuint shader = glCreateShader(shader_type);
    if (!shader)
        {
            SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Error creating shader object\n");
            return -1;
        }

    glShaderSource(shader, 1, &src, NULL);
    glCompileShader(shader);
    GLint compileStatus;

    glGetShaderiv(shader, GL_COMPILE_STATUS, &compileStatus);

    if (!compileStatus)
        {
            GLint logLength;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
            char *logBuffer = new char[logLength];
            
            glGetShaderInfoLog(shader, logLength, NULL, logBuffer);
            SDL_LogError(SDL_LOG_CATEGORY_ERROR, "%s\n", logBuffer);
            delete [] logBuffer;

            return -1;
        }

    return shader;
}
