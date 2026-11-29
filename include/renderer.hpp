#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>
struct Renderer
{
    int width;
    int height;
    SDL_GLContext gl_context;
    SDL_Window *window;

    Renderer(int width, int height);
    void render();
    void destroy();
};
