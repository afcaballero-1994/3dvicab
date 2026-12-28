#include "renderer.hpp"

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
    
    Renderer r{width, height, "./resources/sponza/sponza.obj"};

    if (!SDL_AddEventWatch(on_window_resize, nullptr))
        {
            SDL_Log("SDL_AddEventWatch failed: %s", SDL_GetError());
        }
    
    while(r.run)
    {
        r.handle_input();
        r.render();
    }

    //shader.destroy();
    r.destroy();

    return 0;
}

// ///////////////////////////////////////////////////////////////////////////////
// void reload_shader(unsigned int &program, const std::string &vertex_shader, //
//                    const std::string &fragment_shader) {                    //
//                                                                             //
//     unsigned int reloaded_program =                                         //
//         compile_shader(vertex_shader, fragment_shader);                     //
//                                                                             //
//     if (reloaded_program) {                                                 //
//         glDeleteProgram(program);                                           //
//         program = reloaded_program;                                         //
//     }                                                                       //
// }                                                                           //
// ///////////////////////////////////////////////////////////////////////////////
