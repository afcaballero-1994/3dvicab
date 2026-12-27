#include "model.hpp"
#include "assimp/material.h"
#include "assimp/mesh.h"
#include "assimp/postprocess.h"
#include "assimp/types.h"
#include <cstddef>
#include <filesystem>
#include <glad/gl.h>
#include <iostream>
#include <filesystem>
#include <material.hpp>
#include <optional>
#include <texture.hpp>

Vertex::Vertex(const glm::vec3 &pos, const glm::vec3 &col,
               const glm::vec3 &norm,
               const glm::vec2 &tex_coords)
    : pos(pos), col(col), norm(norm), tex_coords(tex_coords) {};


Model::Model( const std::string& path_file, const float scale, const int numVAO, const int numVBO ) : numVAO(numVAO), numVBO(numVBO), scale(scale), path_file( path_file )
{
    glCreateVertexArrays(numVAO, &VAO);
    glCreateBuffers(numVBO, &VBO);
    dir_path = std::filesystem::path(path_file).parent_path();
    load_model();
    load_data_gpu();
}

std::optional<Texture> load_material_textures(const aiMaterial *material, aiTextureType type, const char *type_name, const std::filesystem::path& dir)
{
    if (material->GetTextureCount(type) == 0)
    {
        std::cerr << "No texture of type: " << type_name << std::endl;
        return std::nullopt;
    }
    aiString str;
    material->GetTexture(type, 0, &str);
    std::filesystem::path text_path = dir / std::filesystem::path(str.C_Str());
    std::cout << "Texture path: " << text_path << std::endl;
    Texture result = Texture(text_path.c_str(), type_name);

    return result;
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

void Model::process_mesh(const aiMesh *mesh, const aiScene *scene)
{
    scene->HasMeshes();
    Mesh object {};
    object.material_idx = mesh->mMaterialIndex;
    object.start_v = vertices.size();
    object.start_i = indices.size();
    total_vertices += mesh->mNumVertices;
    for (size_t i = 0; i < mesh->mNumVertices; i++)
    {
        glm::vec3 pos, norm;
        glm::vec2 texcord;
        pos.x = mesh->mVertices[i].x * scale;
        pos.y = mesh->mVertices[i].y * scale;
        pos.z = mesh->mVertices[i].z * scale;
        if (mesh->HasNormals())
        {
            norm.x = mesh->mNormals[i].x;
            norm.y = mesh->mNormals[i].y;
            norm.z = mesh->mNormals[i].z;
        } else {
            norm.x = 0.0f;
            norm.y = 0.0f;
            norm.z = 0.0f;
        }

        if (mesh->mTextureCoords[0])
        {
            texcord.x = mesh->mTextureCoords[0][i].x;
            texcord.y = mesh->mTextureCoords[0][i].y;
        } else {
            texcord = glm::vec2(0.0f, 0.0f);
        }

        vertices.emplace_back(
            Vertex{pos, glm::vec3(0.0f, 0.0f, 0.0f), norm, texcord});
    }

    for (size_t i = 0; i < mesh->mNumFaces; i++)
    {
        aiFace face = mesh->mFaces[i];

        for (size_t j = 0; j < face.mNumIndices; j++)
        {
            indices.emplace_back(face.mIndices[j]);
        }

    }
    object.end_i = indices.size();
    object.end_v = vertices.size();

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
        std::optional<Texture> diffuse_textures = load_material_textures(material, aiTextureType_DIFFUSE, "texture_diffuse", dir_path);
        Material tmp = {};
        if (diffuse_textures.has_value())
        {
            tmp.diffuse_texture = diffuse_textures.value();
            tmp.has_diffuse = true;
        }
        std::optional<Texture> specular_textures = load_material_textures(material, aiTextureType_SPECULAR, "texture_specular", dir_path);

        if (specular_textures.has_value())
        {
            tmp.has_specular = true;
            tmp.specular_texture = specular_textures.value();
        }

        aiColor3D d_color, s_color, a_color, e_color = aiColor3D(0.0f);
        if (AI_SUCCESS != material->Get(AI_MATKEY_COLOR_DIFFUSE, d_color))
        {
            std::cerr << "Loading default diffuse color for the material" << std::endl;
        }
        if (AI_SUCCESS != material->Get( AI_MATKEY_COLOR_SPECULAR, s_color ))
        {
            std::cerr << "Loading default specular color" << std::endl;
        }
        if (AI_SUCCESS != material->Get( AI_MATKEY_COLOR_AMBIENT, a_color ))
        {
            std::cerr << "Loading default ambient color" << std::endl;
        }
        if ( AI_SUCCESS != material->Get( AI_MATKEY_COLOR_EMISSIVE, e_color ) )
        {
            std::cerr << "Loading default emissive color" << std::endl;
        }
        float opacity = 1.0f;
        float shininess = 0.0f;
        float refraction = 0.0f;

        if ( AI_SUCCESS != material->Get( AI_MATKEY_OPACITY, opacity ) )
        {
            std::cerr << "Loading default opacity" << std::endl;
        }
        if ( AI_SUCCESS != material->Get( AI_MATKEY_SHININESS, shininess ) )
        {
            std::cerr << "Loading default shininess" << std::endl;
        }
        if ( AI_SUCCESS != material->Get( AI_MATKEY_REFRACTI, refraction ) )
        {
            std::cerr << "Loading default refraction" << std::endl;
        }
        tmp.diffuse_color = glm::vec3{d_color.r, d_color.g, d_color.b};
        tmp.specular_color = glm::vec3{s_color.r, s_color.g, s_color.b};
        tmp.ambient_color = glm::vec3{a_color.r, a_color.g, a_color.b};
        tmp.emissive_color = glm::vec3{e_color.r, e_color.g, e_color.b};
        tmp.shininess = shininess;
        tmp.opacity = opacity;
        tmp.refraction = refraction;
        materials.emplace_back(tmp);
    }
}

void Model::load_data_gpu()
{
    std::cout << "Vertices count: " << total_vertices << std::endl;
    GLsizeiptr ver_len = GLsizeiptr(sizeof(Vertex) * vertices.size());
    GLsizeiptr ind_len = GLsizeiptr(sizeof(indices[0]) * indices.size());
    glNamedBufferStorage(VBO, GLsizeiptr(ver_len + ind_len), nullptr,
                         GL_DYNAMIC_STORAGE_BIT);
    
    glNamedBufferSubData(VBO, 0, ver_len, vertices.data());
    glNamedBufferSubData(VBO, ver_len, ind_len, indices.data());

    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, VBO);
    glVertexArrayElementBuffer(VAO, VBO);
}


void Model::draw()
{
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, VBO);
    glBindVertexArray(VAO);
    unsigned long ind_offset = sizeof(Vertex) * vertices.size();

    for (const Mesh& mesh : meshes)
    {
        if (materials[mesh.material_idx].has_diffuse)
        {
            materials[mesh.material_idx].diffuse_texture.bind(0);
        }
        if (materials[mesh.material_idx].has_specular)
        {
            materials[mesh.material_idx].specular_texture.bind(1);
        }
        size_t offset = ind_offset + mesh.start_i * sizeof(unsigned int);
        glDrawElementsBaseVertex(GL_TRIANGLES, static_cast<GLsizei>(mesh.end_i - mesh.start_i), GL_UNSIGNED_INT,
                                 reinterpret_cast<void *>(offset), static_cast<GLint>(mesh.start_v));
    }
}

void Model::destroy()
{
    glDeleteVertexArrays(numVAO, &VAO);
    glDeleteBuffers(numVBO, &VBO);
}
