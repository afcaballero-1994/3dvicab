#include "renderer.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_oldnames.h>
#include <glad/gl.h>
#include <SDL3/SDL.h>
#include <glm/ext/matrix_transform.hpp> // glm::translate, glm::rotate, glm::scale
#include <glm/ext/matrix_clip_space.hpp> // glm::perspective
#include <glm/ext/scalar_constants.hpp> // glm::pi
#include "shader.hpp"
#include "model.hpp"
#include "camera.hpp"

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
    
    Renderer r{width, height};
    
    Shader shader{"./resources/triangle.vert", "./resources/triangle.frag"};

    // Model object { "./resources/backpack/backpack.obj" };
    Model object { "./resources/sponza/sponza.obj" };

    GLuint matUBO;
    struct Matrices {
        glm::mat4 projection;
        glm::mat4 view;
        glm::mat4 model;
        glm::vec3 pos;
        Matrices(glm::mat4 p, glm::mat4 v, glm::mat4 m)
            : projection(p), view(v), model(m), pos(glm::vec3(1.0f)){};
    };

    Camera cam = Camera(glm::vec3 { 0.0f, 0.0f, 3.0f });
    Matrices ma = Matrices( glm::mat4 {1.0f}, glm::lookAt(cam.pos, cam.pos + cam.front, cam.up), glm::mat4 {1.0f} );
    ma.pos = cam.pos;
    glCreateBuffers(1, &matUBO);
    glNamedBufferData(matUBO, sizeof(Matrices), &ma, GL_DYNAMIC_DRAW);

    if (!SDL_AddEventWatch(on_window_resize, nullptr))
        {
            SDL_Log("SDL_AddEventWatch failed: %s", SDL_GetError());
        }

    bool run {true};
    SDL_Event e;
    glUseProgram(shader.id);
    
    while(run)
        {
            while(SDL_PollEvent(&e))
                {
                    if (e.type == SDL_EVENT_QUIT)
                        {
                            run = false;
                        }
                        if ((e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP)
                            && e.button.button == SDL_BUTTON_LEFT)
                        {
                            SDL_SetWindowRelativeMouseMode(r.window, e.button.down);
                        }
                        if (e.type == SDL_EVENT_MOUSE_MOTION && (e.motion.state & SDL_BUTTON_LMASK))
                        {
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
            ma = {ma.projection, glm::mat4{1.0f}, glm::mat4{1.0f}};
            ma.projection = glm::perspective(glm::radians(cam.zoom),
                                             static_cast<float>(width) / static_cast<float>(height),
                                             1.0f, 10000.0f
                                            );
            ma.view = cam.get_view_matrix();
            ma.model = glm::mat4(1.0f);
            ma.pos = cam.pos;
            
            glNamedBufferSubData(matUBO, 0, sizeof(Matrices), &ma);
            GLuint blockIndex = glGetProgramResourceIndex(shader.id,
                                                          GL_UNIFORM_BLOCK, "MatrixBlock");

            glUniformBlockBinding(shader.id, blockIndex, 0);
            glBindBufferBase(GL_UNIFORM_BUFFER, 0, matUBO);

            glClearColor(0.11f, 0.14f, 0.18f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            
            object.draw();
            SDL_GL_SwapWindow(r.window);
        }

    object.destroy();
    shader.destroy();
    r.destroy();

    return 0;
}

/////////////////////////////////////////////////////////////////////////////////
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
/////////////////////////////////////////////////////////////////////////////////
