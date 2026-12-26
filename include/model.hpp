#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <vector>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include "texture.hpp"

struct Vertex
{
    glm::vec3 pos;
    glm::vec3 col;
    glm::vec3 norm;
    glm::vec2 tex_coords;

    Vertex(const glm::vec3 &pos, const glm::vec3 &col,
           const glm::vec3 &norm,
           const glm::vec2 &tex_coords);
};

struct Mesh
{
    unsigned int VBO, VAO;
    int numVAO, numVBO;
    bool uploaded = false;
    unsigned int material_idx;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    Mesh(const int numVAO = 1, const int numVBO = 1);
    void draw();
    void load_data_gpu();
    void destroy();
};


struct Model
{
    std::vector<Mesh> meshes;
    const std::string path_file;
    std::string dir_path;
    float scale;
    std::vector<Texture> textures;
    Model(const std::string& path_file, const float scale = 0.1f);
    void load_model();
    void process_node( const aiNode *node, const aiScene *scene );
    void process_mesh( const aiMesh *mesh, const aiScene *scene );
    void draw();
    void destroy();
};
