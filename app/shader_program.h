#pragma once

#include <glbinding/gl/types.h>

#include "shader.h"

#include <vector>

class ShaderProgram
{
private:
    gl::GLuint m_handle;

public:
    ShaderProgram(const std::vector<Shader>& shaders);
    ~ShaderProgram();
    void use();
};
