#include "mesh.hpp"
#include "assimp/material.h"
#include "assimp/types.h"
#include <cstddef>
#include <glad/gl.h>
#include <iostream>
#include <filesystem>

Vertex::Vertex(const glm::vec3 &pos, const glm::vec3 &col,
               const glm::vec3 &norm,
               const glm::vec2 &tex_coords)
    : pos(pos), col(col), norm(norm), tex_coords(tex_coords) {};

Mesh::Mesh(const char *path_file, const int numVAO, const int numVBO) : numVAO(numVAO), numVBO(numVBO), path_file(path_file)
{
    glCreateVertexArrays(numVAO, &VAO);
    glCreateBuffers(numVBO, &VBO);
    load_data_gpu();
}

std::vector<Texture> load_material_textures(const aiMaterial *material, aiTextureType type, const char *type_name, const char *directory)
{
    std::string dir = std::string(directory);
    dir.append("/");
    std::vector<Texture> results;
    for (size_t i = 0; i < material->GetTextureCount(type); i++)
    {
        aiString str;
        material->GetTexture(type, i, &str);
        std::string namef = std::string(str.C_Str());
        std::string co = dir + namef;
        std::cout << co << std::endl;
        Texture tex = Texture(co.c_str(), type_name);
        results.emplace_back(tex);
    }

    return results;
}

void Mesh::process_mesh()
{
    Assimp::Importer importer{};
    const aiScene *scene =
        importer.ReadFile(path_file, aiProcess_Triangulate | aiProcess_FlipUVs |
                                    aiProcess_GenSmoothNormals);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE ||
        !scene->mRootNode) {
        std::cerr << "Error::Assimp::" << importer.GetErrorString() << std::endl;
        return;
    }

    aiNode *node = scene->mRootNode;
    std::filesystem::path dir = std::filesystem::path(path_file).parent_path();

    for (size_t n = 0; n < node->mNumChildren; n++)
    {
        aiNode *cur_node = node->mChildren[n];
        for (size_t i = 0; i < cur_node->mNumMeshes; i++)
        {
            aiMesh *m = scene->mMeshes[cur_node->mMeshes[i]];

            unsigned long int offset = vertices.size();
            for (size_t j = 0; j < m->mNumVertices; j++)
            {
                glm::vec3 pos, norm;
                glm::vec2 texcord;
                pos.x = m->mVertices[j].x;
                pos.y = m->mVertices[j].y;
                pos.z = m->mVertices[j].z;
                norm.x = m->mNormals[j].x;
                norm.y = m->mNormals[j].y;
                norm.z = m->mNormals[j].z;
                if (m->mTextureCoords[0])
                {
                    texcord.x = m->mTextureCoords[0][j].x;
                    texcord.y = m->mTextureCoords[0][j].y;
                } else
                {
                    texcord = glm::vec2(0.0f, 0.0f);
                }

                vertices.emplace_back(Vertex{
                    pos,
                    glm::vec3(0.0f, 0.0f, 0.0f),norm, texcord});
            }
            for (size_t k = 0; k < m->mNumFaces; k++)
            {
                aiFace face = m->mFaces[k];
                for (size_t l = 0; l < face.mNumIndices; l++)
                {
                    indices.emplace_back(face.mIndices[l] + offset);
                }
            }
        }
    }
    size_t n_materials = scene->mNumMaterials;
    for (size_t i = 0; i < n_materials; i++)
    {
        const aiMaterial*mat = scene->mMaterials[i];
        std::vector<Texture> diffuse_textures = load_material_textures(mat, aiTextureType_DIFFUSE, "texture_diffuse", dir.c_str());
        textures.append_range(diffuse_textures);
        std::vector<Texture> specular_textures = load_material_textures(mat, aiTextureType_SPECULAR, "texture_specular", dir.c_str());
        textures.append_range(specular_textures);
        std::vector<Texture> normal_textures = load_material_textures(mat, aiTextureType_HEIGHT, "texture_normal", dir.c_str());
        textures.append_range(normal_textures);

        std::vector<Texture> height_textures = load_material_textures(mat, aiTextureType_AMBIENT, "texture_height", dir.c_str());
    }
}

void Mesh::load_data_gpu()
{
    process_mesh();
    for (size_t i = 0; i < textures.size(); i++)
    {
        std::cout << "Texture unit: " << i << std::endl;
        textures[i].bind(i);
    }
    GLsizeiptr ver_len = GLsizeiptr(sizeof(Vertex) * vertices.size());
    GLsizeiptr ind_len = GLsizeiptr(sizeof(indices[0]) * indices.size());
    glNamedBufferStorage(VBO, GLsizeiptr(ver_len + ind_len), nullptr,
                         GL_DYNAMIC_STORAGE_BIT);
    
    glNamedBufferSubData(VBO, 0, ver_len, vertices.data());
    glNamedBufferSubData(VBO, ver_len, ind_len, indices.data());

    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, VBO);
    glVertexArrayElementBuffer(VAO, VBO);

    glBindVertexArray(VAO);
}

void Mesh::destroy() {
    glDeleteVertexArrays(numVAO, &VAO);
    glDeleteBuffers(numVBO, &VBO);
}

void Mesh::draw() {
    unsigned long ind_offset = sizeof(Vertex) * vertices.size();
    glDrawElements(GL_TRIANGLES, (GLsizei)indices.size(), GL_UNSIGNED_INT, (void *)ind_offset);
}
