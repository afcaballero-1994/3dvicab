#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <vector>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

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
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    Mesh(const int numVAO = 1, const int numVBO = 1);
    void process_mesh();
    void draw();
    void load_data_gpu();
    void destroy();
};
