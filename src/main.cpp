#include "renderer.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_oldnames.h>
#include <glad/gl.h>
#include <SDL3/SDL.h>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <glm/ext/matrix_transform.hpp> // glm::translate, glm::rotate, glm::scale
#include <glm/ext/matrix_clip_space.hpp> // glm::perspective
#include <glm/ext/scalar_constants.hpp> // glm::pi
#include "shader.hpp"
#include "mesh.hpp"
#include "texture.hpp"
#include <iostream>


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

void processMesh(Mesh *obj, aiNode *node, const aiScene *scene)
{
    for (size_t i = 0; i < node->mNumMeshes; i++) {
        aiMesh *m = scene->mMeshes[node->mMeshes[i]];

        unsigned long int offset = obj->vertices.size();
        for (size_t j = 0; j < m->mNumVertices; j++) {
            glm::vec3 pos, norm;
            glm::vec2 texcord;
            pos.x = m->mVertices[j].x;
            pos.y = m->mVertices[j].y;
            pos.z = m->mVertices[j].z;
            norm.x = m->mNormals[j].x;
            norm.y = m->mNormals[j].y;
            norm.z = m->mNormals[j].z;
            if (m->mTextureCoords[0]) {
                texcord.x = m->mTextureCoords[0][j].x;
                texcord.y = m->mTextureCoords[0][j].y;
            } else {
                texcord = glm::vec2(0.0f, 0.0f);
            }

            obj->vertices.emplace_back(Vertex{
                    pos,
                    glm::vec3(0.0f, 0.0f, 0.0f),norm, texcord});
        }
        for (size_t k = 0; k < m->mNumFaces; k++) {
            aiFace face = m->mFaces[k];
            for (size_t l = 0; l < face.mNumIndices; l++) {
                obj->indices.emplace_back(face.mIndices[l] + offset);
            }
        }
    }
    for (size_t i = 0; i < node->mNumChildren; i++) {
        processMesh(obj, node->mChildren[i], scene);
    }
}

int main()
{
    constexpr int scale { 100 };
    constexpr int width { 16 * scale };
    constexpr int height { 9 * scale };
    
    Renderer r{width, height};
    
    Shader shader{"./resources/triangle.vert", "./resources/triangle.frag"};
    Assimp::Importer importer {};
    const char *pfile = "./resources/backpack/backpack.obj";
    const aiScene *scene =
        importer.ReadFile(pfile, aiProcess_Triangulate | aiProcess_FlipUVs |
                                     aiProcess_GenSmoothNormals);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE ||
        !scene->mRootNode) {
        std::cout << "Error::Assimp::" << importer.GetErrorString()
                  << std::endl;
        return 1;
    }

    Mesh object {};

    aiNode *n = scene->mRootNode;
    processMesh(&object, n, scene);
    std::cout << "Model size: "
              << (sizeof(Vertex) * object.vertices.size() >> 20) << " mib" << std::endl;
    object.load_data_gpu();

    Texture tex1 = Texture("./resources/backpack/diffuse.jpg");
    tex1.bind(0);
    glm::mat4 projection{glm::mat4(1.0f)};
    projection = glm::perspective(glm::radians(45.0f),
                                  (float)width / (float)height,
                                  0.1f, 100.0f);

    GLuint matUBO;
    struct Matrices {
        glm::mat4 projection;
        glm::mat4 view;
        glm::mat4 model;
        Matrices(glm::mat4 p, glm::mat4 v, glm::mat4 m)
            : projection(p), view(v), model(m){};
    };
    Matrices ma = {glm::mat4{1.0f}, glm::mat4{1.0f}, glm::mat4{1.0f}};
    ma.view = glm::lookAt(
                          glm::vec3(0.0f, 0.0f, -6.0f),
                          glm::vec3(0.0f, 0.0f, 0.0f),
                          glm::vec3(0.0f, 1.0f, 0.0f)
                         );
    glCreateBuffers(1, &matUBO);
    glNamedBufferData(matUBO, sizeof(Matrices), &ma, GL_DYNAMIC_DRAW);

    if (!SDL_AddEventWatch(on_window_resize, nullptr))
        {
            SDL_Log("SDL_AddEventWatch failed: %s", SDL_GetError());
        }

    bool run {true};
    SDL_Event e;
    glUseProgram(shader.id);
    glEnable(GL_DEPTH_TEST);

    glm::vec3 t {0.0f, 0.0f, 0.0f};
    
    
    while(run)
        {
            while(SDL_PollEvent(&e))
                {
                    if (e.type == SDL_EVENT_QUIT)
                        {
                            run = false;
                        }
                    if (e.type == SDL_EVENT_KEY_DOWN)
                        {
                            if (e.key.key == SDLK_S)
                                {
                                    t += glm::vec3{0.0f, 0.0f, -0.01f};
                                }
                            if (e.key.key == SDLK_W)
                                {
                                    t += glm::vec3{0.0f, 0.0f, 0.1f};
                                }
                            if (e.key.key == SDLK_A)
                                {
                                    t += glm::vec3{0.1f, 0.0f, 0.0f};
                                }
                            if (e.key.key == SDLK_D)
                                {
                                    t += glm::vec3{-0.1f, 0.0f, 0.0f};
                                }
                            if (e.key.key == SDLK_ESCAPE)
                                {
                                    run = false;
                                }
                        }
                    
                }
            ma = {projection, glm::mat4{1.0f}, glm::mat4{1.0f}};
            //ma.projection = projection;
            ma.view = glm::translate(ma.view, t);
            ma.model = glm::rotate(
                                   ma.model, 0.0f, glm::vec3(1.0f, 0.0f, 0.0f));
            glNamedBufferSubData(matUBO, 0, sizeof(Matrices), &ma);
            GLuint blockIndex = glGetProgramResourceIndex(shader.id,
                                                          GL_UNIFORM_BLOCK, "MatrixBlock");

            glUniformBlockBinding(shader.id, blockIndex, 0);
            glBindBufferBase(GL_UNIFORM_BUFFER, blockIndex, matUBO);

            glClearColor(0.11f, 0.14f, 0.18f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            
            object.draw();
            SDL_GL_SwapWindow(r.window);
            //r.render();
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
