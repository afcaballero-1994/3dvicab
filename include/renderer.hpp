#pragma once

#include <camera.hpp>
#include <glad/gl.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>
#include <glm/glm.hpp>
#include "model.hpp"
#include "shader.hpp"

struct Matrices {
    glm::mat4 projection;
    glm::mat4 view;
    glm::mat4 model;
    glm::vec3 pos;
    Matrices(glm::mat4 p, glm::mat4 v, glm::mat4 m);
    Matrices();
};

struct Renderer
{
    int width;
    int height;
    unsigned int VBO, VAO;
    GLuint matUBO;
    bool run = true;
    SDL_GLContext gl_context;
    SDL_Window *window;
    Matrices ma;
    Camera cam;
    Model model;
    Shader shader;

    Renderer(int width, int height, const std::string& path_file);
    void render();
    void load_data_gpu();
    void destroy();
    void handle_input();
};

