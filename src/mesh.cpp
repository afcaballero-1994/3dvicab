#include "mesh.hpp"
#include <glad/gl.h>

Vertex::Vertex(const glm::vec3 &pos, const glm::vec3 &col,
               const glm::vec3 &norm,
               const glm::vec2 &tex_coords)
    : pos(pos), col(col), norm(norm), tex_coords(tex_coords) {};

Mesh::Mesh(const int numVAO, const int numVBO) : numVAO(numVAO), numVBO(numVBO)
{
    glCreateVertexArrays(numVAO, &VAO);
    glCreateBuffers(numVBO, &VBO);
}

void Mesh::load_data_gpu()
{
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
