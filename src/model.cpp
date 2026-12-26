#include "model.hpp"
#include "assimp/material.h"
#include "assimp/mesh.h"
#include "assimp/types.h"
#include <cstddef>
#include <filesystem>
#include <glad/gl.h>
#include <iostream>
#include <filesystem>

Vertex::Vertex(const glm::vec3 &pos, const glm::vec3 &col,
               const glm::vec3 &norm,
               const glm::vec2 &tex_coords)
    : pos(pos), col(col), norm(norm), tex_coords(tex_coords) {};

Mesh::Mesh( const int numVAO, const int numVBO ) : numVAO(numVAO), numVBO(numVBO)
{
    glCreateVertexArrays(numVAO, &VAO);
    glCreateBuffers(numVBO, &VBO);
}

Model::Model( const std::string& path_file, const float scale ) : path_file( path_file ), scale(scale)
{
    std::filesystem::path dir = std::filesystem::path(path_file).parent_path();
    dir_path = dir.string();
    load_model();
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

void Model::process_node( const aiNode *node, const aiScene *scene )
{
    for (size_t i = 0; i < node->mNumMeshes; i++)
    {
        const aiMesh *cur_mesh = scene->mMeshes[node->mMeshes[i]];
        process_mesh(cur_mesh, scene);
    }

    for (size_t i = 0; i < node->mNumChildren; i++)
    {
        process_node(node->mChildren[i], scene);
    }
}

void Model::process_mesh(const aiMesh *mesh, const aiScene *scene) {

    Mesh object = Mesh();
    object.material_idx = mesh->mMaterialIndex;
    for (size_t i = 0; i < mesh->mNumVertices; i++)
    {
        glm::vec3 pos, norm;
        glm::vec2 texcord;
        pos.x = mesh->mVertices[i].x * scale;
        pos.y = mesh->mVertices[i].y * scale;
        pos.z = mesh->mVertices[i].z * scale;
        norm.x = mesh->mNormals[i].x;
        norm.y = mesh->mNormals[i].y;
        norm.z = mesh->mNormals[i].z;

        if (mesh->mTextureCoords[0])
        {
            texcord.x = mesh->mTextureCoords[0][i].x;
            texcord.y = mesh->mTextureCoords[0][i].y;
        } else {
            texcord = glm::vec2(0.0f, 0.0f);
        }

        object.vertices.emplace_back(
            Vertex{pos, glm::vec3(0.0f, 0.0f, 0.0f), norm, texcord});
    }

    for (size_t i = 0; i < mesh->mNumFaces; i++)
    {
        aiFace face = mesh->mFaces[i];

        for (size_t j = 0; j < face.mNumIndices; j++)
        {
            object.indices.emplace_back(face.mIndices[j]);
        }

    }

    // const aiMaterial *mat = scene->mMaterials[mesh->mMaterialIndex];
    // std::vector<Texture> diffuse_textures = load_material_textures(
    //     mat, aiTextureType_DIFFUSE, "texture_diffuse", dir_path.c_str());
    // object.textures.append_range(diffuse_textures);
    // std::vector<Texture> specular_textures = load_material_textures(
    //     mat, aiTextureType_SPECULAR, "texture_specular", dir_path.c_str());
    // object.textures.append_range(specular_textures);
    // std::vector<Texture> normal_textures = load_material_textures(
    //     mat, aiTextureType_HEIGHT, "texture_normal", dir_path.c_str());
    // object.textures.append_range(normal_textures);
    //
    // std::vector<Texture> height_textures = load_material_textures(
    //     mat, aiTextureType_AMBIENT, "texture_height", dir_path.c_str());
    // object.textures.append_range(height_textures);

    meshes.push_back(object);
}

void Model::load_model() {
    Assimp::Importer importer{};
    const aiScene *scene =
        importer.ReadFile(path_file, aiProcess_Triangulate |
                                        aiProcess_GenSmoothNormals);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE ||
        !scene->mRootNode) {
        std::cerr << "Error::Assimp::" << importer.GetErrorString() << std::endl;
        return;
    }

    const aiNode *node = scene->mRootNode;

    process_node(node, scene);

    for (size_t i = 0; i < scene->mNumMaterials; i++)
    {
        const aiMaterial *material = scene->mMaterials[i];
        std::vector<Texture> diffuse_textures = load_material_textures(material, aiTextureType_DIFFUSE, "texture_diffuse", dir_path.c_str());
        textures.append_range(diffuse_textures);
    }
}

void Mesh::load_data_gpu()
{
    if (uploaded)
    {
        return;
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
    uploaded = true;
}

void Mesh::destroy() {
    glDeleteVertexArrays(numVAO, &VAO);
    glDeleteBuffers(numVBO, &VBO);
}

void Mesh::draw() {
    if (indices.empty())
    {
        return;
    }
    load_data_gpu();
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, VBO);
    glBindVertexArray(VAO);
    unsigned long ind_offset = sizeof(Vertex) * vertices.size();
    glDrawElements(GL_TRIANGLES, (GLsizei)indices.size(), GL_UNSIGNED_INT, (void *)ind_offset);
    glBindVertexArray(0);
}

void Model::draw()
{
    for (auto& mesh : meshes)
    {
        if (mesh.material_idx < textures.size() )
        {
            glBindTextureUnit(0, mesh.material_idx);
        }

        //glBindTextureUnit(1, specular);
        mesh.draw();
    }
}

void Model::destroy()
{
    for (auto& mesh : meshes)
    {
        mesh.destroy();
    }
}
