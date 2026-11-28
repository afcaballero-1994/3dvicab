#include "SDL3/SDL_init.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include <iostream>
#include <SDL3/SDL.h>

int main() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Could not initiliaze SDL: " << SDL_GetError() << std::endl;
        return -1;
    }
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer { nullptr };

    bool createWandRResult {SDL_CreateWindowAndRenderer("Example", 640, 480, SDL_WINDOW_RESIZABLE, &window, &renderer)};
    if (!createWandRResult) {
        std::cerr << "Could not create window and renderer: " << SDL_GetError() << std::endl;
        return -1;
    }

    SDL_SetRenderVSync(renderer, 1);

    bool run {true};
    SDL_Event e;
    while(run) {
        while(SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) {
                run = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
