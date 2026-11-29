#include <glad/gl.h>
#include "renderer.hpp"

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
