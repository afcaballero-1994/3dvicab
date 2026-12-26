#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <vector>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include "material.hpp"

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
    unsigned int start_v = 0;
    unsigned int end_v;
    unsigned int start_i;
    unsigned int end_i;
    unsigned int material_idx;
    Mesh();
    void draw();
    void destroy();
};


struct Model
{
    unsigned int VBO, VAO;
    int numVAO, numVBO;

    float scale;
    const std::string path_file;
    std::string dir_path;
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Material> materials;
    std::vector<Mesh> meshes;



    Model(const std::string& path_file, const float scale = 0.1f, const int numVAO = 1, const int numVBO = 1);
    void load_model();
    void process_node( const aiNode *node, const aiScene *scene );
    void process_mesh( const aiMesh *mesh, const aiScene *scene );
    void load_data_gpu();
    void draw();
    void destroy();
};
