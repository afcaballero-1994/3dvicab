#include <glad/gl.h>
#include "renderer.hpp"
#include <iostream>

void message_callback(GLenum source, GLenum type, GLuint id, GLenum severity,
                      GLsizei length, GLchar const *message,
                      void const *user_param);

Renderer::Renderer(int width, int height): width(width), height(height)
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
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDebugMessageCallback(message_callback, nullptr);
    glViewport(0, 0, width, height);
}

void Renderer::render()
{
    glClearColor(0.11f, 0.14f, 0.18f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    SDL_GL_SwapWindow(window);
}

void Renderer::destroy()
{
    SDL_GL_DestroyContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    SDL_Log("Destroy window renderer called\n");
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
