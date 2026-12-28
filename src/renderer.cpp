#include <glad/gl.h>
#include "renderer.hpp"
#include "camera.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include <iostream>

namespace {
    const glm::vec3 default_camera_pos {0.0f, 0.0f, 3.0f};
}

void message_callback(GLenum source, GLenum type, GLuint id, GLenum severity,
                      GLsizei length, GLchar const *message,
                      void const *user_param);

Renderer::Renderer(int width, int height, const std::string& path_file): width(width), height(height), model(path_file)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
        {
            SDL_Log("SDL_Init failed %s", SDL_GetError());
            return;
        }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    window =  SDL_CreateWindow(
                               "3dvicab",
                               width,
                               height,
                               SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
                              );
    if (!window)
        {
            SDL_Log("SDL_CreateWindow failed %s", SDL_GetError());
            return;
        }

    gl_context = SDL_GL_CreateContext(window);

    if (!gl_context)
        {
            SDL_Log("SDL_GL_CreateContext failed: %s", SDL_GetError());
            return;
        }
    SDL_GL_MakeCurrent(window, gl_context);
    SDL_GL_SetSwapInterval(1);

    if (!gladLoadGL(SDL_GL_GetProcAddress))
        {
            SDL_Log("failed to initialize glad");
            SDL_GL_DestroyContext(gl_context);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return;
        }

    glCreateVertexArrays(1, &VAO);
    glCreateBuffers(1, &VBO);
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDebugMessageCallback(message_callback, nullptr);
    glViewport(0, 0, width, height);

    glCreateBuffers(1, &matUBO);
    cam = Camera(default_camera_pos);
    ma = Matrices( glm::mat4 {1.0f}, glm::lookAt(cam.pos, cam.pos + cam.front, cam.up), glm::mat4 {1.0f} );
    ma.pos = cam.pos;
    glNamedBufferData(matUBO, sizeof(Matrices), &ma, GL_DYNAMIC_DRAW);
    shader = Shader{"./resources/triangle.vert", "./resources/triangle.frag"};
    model.load_model();
    load_data_gpu();
}

void Renderer::render()
{
    glUseProgram(shader.id);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, VBO);
    glBindVertexArray(VAO);
    ma.projection = glm::perspective(glm::radians(cam.zoom),
                                     static_cast<float>(width) / static_cast<float>(height),
                                     1.0f, 10000.0f
    );
    ma.view = cam.get_view_matrix();
    ma.model = glm::mat4(1.0f);
    ma.pos = cam.pos;

    glClearColor(0.11f, 0.14f, 0.18f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glNamedBufferSubData(matUBO, 0, sizeof(Matrices), &ma);
    glBindBufferBase(GL_UNIFORM_BUFFER, 0, matUBO);

    model.draw();

    SDL_GL_SwapWindow(window);
}

void Renderer::destroy()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    model.destroy();
    shader.destroy();
    SDL_GL_DestroyContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    SDL_Log("Destroy window renderer called\n");
}


void Renderer::handle_input()
{
    SDL_Event e;
    while (SDL_PollEvent(&e))
    {
        if (e.type == SDL_EVENT_QUIT) {
            run = false;
        }
        if ((e.type == SDL_EVENT_MOUSE_BUTTON_DOWN ||
            e.type == SDL_EVENT_MOUSE_BUTTON_UP) &&
            e.button.button == SDL_BUTTON_LEFT) {
            SDL_SetWindowRelativeMouseMode(window, e.button.down);
            }
            if (e.type == SDL_EVENT_MOUSE_MOTION &&
                (e.motion.state & SDL_BUTTON_LMASK)) {
                cam.rotate(e.motion.xrel, e.motion.yrel);
                }
                if (e.type == SDL_EVENT_KEY_DOWN)
                {
                    if (e.key.key == SDLK_S)
                    {
                        cam.pos -= cam.front * 1.3f;
                    }
                    if (e.key.key == SDLK_W)
                    {
                        cam.pos += cam.front * 1.3f;
                    }
                    if (e.key.key == SDLK_A)
                    {
                        cam.pos -= cam.right * 1.3f;
                    }
                    if (e.key.key == SDLK_D)
                    {
                        cam.pos += cam.right * 1.3f;
                    }
                    if (e.key.key == SDLK_Q)
                    {
                        cam.pos += glm::vec3{0.0f, 1.3f, 0.0f};
                    }
                    if (e.key.key == SDLK_ESCAPE)
                    {
                        run = false;
                    }
                }
                if (e.type == SDL_EVENT_MOUSE_WHEEL)
                {
                    cam.zoom += e.wheel.y;
                }
    }
}


void Renderer::load_data_gpu()
{
    GLsizeiptr ver_len = GLsizeiptr(sizeof(Vertex) * model.vertices.size());
    GLsizeiptr ind_len = GLsizeiptr(sizeof(model.indices[0]) * model.indices.size());
    glNamedBufferStorage(VBO, GLsizeiptr(ver_len + ind_len), nullptr,
                         GL_DYNAMIC_STORAGE_BIT);

    glNamedBufferSubData(VBO, 0, ver_len, model.vertices.data());
    glNamedBufferSubData(VBO, ver_len, ind_len, model.indices.data());

    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, VBO);
    glVertexArrayElementBuffer(VAO, VBO);
}

void message_callback(GLenum source, GLenum type, GLuint id, GLenum severity,
                      GLsizei length, GLchar const *message,
                      void const *user_param)
{
    (void)user_param;
    (void)length;
    const char *src_str = [source]()
    {
        switch (source)
            {
            case GL_DEBUG_SOURCE_API:
                {
                    return "API";
                }
            case GL_DEBUG_SOURCE_WINDOW_SYSTEM:
                {
                    return "WINDOW SYSTEM";
                }
            case GL_DEBUG_SOURCE_SHADER_COMPILER:
                {
                    return "SHADER COMPILER";
                }
            case GL_DEBUG_SOURCE_THIRD_PARTY:
                {
                    return "THIRD PARTY";
                }
            case GL_DEBUG_SOURCE_APPLICATION:
                {
                    return "APPLICATION";
                }
            case GL_DEBUG_SOURCE_OTHER:
                {
                    return "OTHER";
                }
            default:
                return "UNKNOWN";
            }
    }();

    const char *type_str = [type]()
    {
        switch (type)
            {
            case GL_DEBUG_TYPE_ERROR:
                {
                    return "ERROR";
                }
            case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:
                {
                    return "DEPRECATED BEHAVIOR";
                }
            case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:
                {
                    return "UNDEFINED BEHAVIOR";
                }
            case GL_DEBUG_TYPE_PORTABILITY:
                {
                    return "PORTABILITY";
                }
            case GL_DEBUG_TYPE_PERFORMANCE:
                {
                    return "PERFORMANCE";
                }
            case GL_DEBUG_TYPE_MARKER:
                {
                    return "MARKER";
                }
            case GL_DEBUG_TYPE_OTHER:
                {
                    return "OTHER";
                }
            default:
                return "UNKNOWN";
            }
    }();

    const char *severity_str = [severity]()
    {
        switch(severity)
            {
            case GL_DEBUG_SEVERITY_NOTIFICATION:
                {
                    return "NOTIFICATION";
                }
            case GL_DEBUG_SEVERITY_LOW:
                {
                    return "LOW";
                }
            case GL_DEBUG_SEVERITY_MEDIUM:
                {
                    return "MEDIUM";
                }
            case GL_DEBUG_SEVERITY_HIGH:
                {
                    return "HIGH";
                }
            default:
                {
                    return "UNKNOWN";
                }
            }
    }();

    std::cerr << src_str << " " << type_str << ": " << severity_str << " " << id << ": " << message << "\n";
}



Matrices::Matrices(glm::mat4 p, glm::mat4 v, glm::mat4 m): projection(p), view(v), model(m), pos(glm::vec3(1.0f)){};
Matrices::Matrices(){};
