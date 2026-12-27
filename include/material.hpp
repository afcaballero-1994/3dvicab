#pragma once

#include <glm/glm.hpp>
#include "texture.hpp"


struct Material
{
    glm::vec3 diffuse_color;
    glm::vec3 specular_color;
    glm::vec3 ambient_color;
    glm::vec3 emissive_color;
    float shininess;
    float opacity;
    float refraction;
    bool has_diffuse = false;
    bool has_specular = false;
    Texture diffuse_texture;
    Texture specular_texture;
};
