#include "renderer.hpp"
#include <glad/gl.h>
#include <SDL3/SDL.h>

bool SDLCALL on_window_resize(void *userdata, SDL_Event *event)
{
    (void) userdata;
    switch (event->type)
        {
        case SDL_EVENT_WINDOW_RESIZED:
            SDL_Log("Window resized, new size. W: %d H: %d", event->window.data1, event->window.data2);
            glViewport(0, 0, event->window.data1, event->window.data2);
        }

    return true;
}

int main()
{
    constexpr int scale { 100 };
    constexpr int width { 16 * scale };
    constexpr int height { 9 * scale };
    
    Renderer r(width, height);

    if (!SDL_AddEventWatch(on_window_resize, nullptr))
        {
            SDL_Log("SDL_AddEventWatch failed: %s", SDL_GetError());
        }

    bool run {true};
    SDL_Event e;
    
    while(run)
        {
            while(SDL_PollEvent(&e))
                {
                    if (e.type == SDL_EVENT_QUIT) {
                        run = false;
                    }
                }
            
            r.render();
        }

    r.destroy();

    return 0;
}
