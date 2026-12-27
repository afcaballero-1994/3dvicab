#pragma once

#include <glad/gl.h>
#include <string>

struct Texture {
    unsigned int ID;
    std::string type;
    Texture();
    Texture(char const *filename, const std::string &type = "diffuse");
    void bind(unsigned int loc);
    void destroy();
};
