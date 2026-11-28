#include <glad/gl.h>
#include <SDL3/SDL.h>

bool SDLCALL on_window_resize(void *userdata, SDL_Event *event)
{
    (void) userdata;
    switch (event->type)
        {
        case SDL_EVENT_WINDOW_RESIZED:
            glViewport(0, 0, event->window.data1, event->window.data2);
        }

    return true;
}

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
        {
            SDL_Log("SDL_Init failed %s", SDL_GetError());
            return 1;
        }

    constexpr int scale { 100 };
    constexpr int width { 16 * scale };
    constexpr int height { 9 * scale };

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    SDL_Window *window {SDL_CreateWindow(
                                         "3dvicab",
                                         width,
                                         height,
                                         SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
                                        )};
    if (!window)
        {
            SDL_Log("SDL_CreateWindow failed %s", SDL_GetError());
            SDL_Quit();
            return 1;
        }

    SDL_GLContext gl_context { SDL_GL_CreateContext(window) };
    if (!gl_context)
        {
            SDL_Log("SDL_GL_CreateContext failed: %s", SDL_GetError());
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 1;
        }

    SDL_GL_MakeCurrent(window, gl_context);
    SDL_GL_SetSwapInterval(1);

    if (!gladLoadGL(SDL_GL_GetProcAddress))
        {
            SDL_Log("failed to initialize glad");
            SDL_GL_DestroyContext(gl_context);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 1;
        }

    glViewport(0, 0, width, height);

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
            
            glClearColor(0.11f, 0.14f, 0.18f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            SDL_GL_SwapWindow(window);
        }

    SDL_GL_DestroyContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
