#pragma once

#include <glbinding/gl/boolean.h>
#include <glbinding/gl/types.h>
#include <glm/glm.hpp>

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

    #define SET_UNIFORM_HDR(type) \
    void set_uniform(const char* variable, type value)

    SET_UNIFORM_HDR(gl::GLboolean);
    SET_UNIFORM_HDR(gl::GLfloat);
    SET_UNIFORM_HDR(glm::vec2);
    SET_UNIFORM_HDR(glm::vec3);
    SET_UNIFORM_HDR(glm::vec4);
    SET_UNIFORM_HDR(gl::GLint);
    SET_UNIFORM_HDR(glm::ivec2);
    SET_UNIFORM_HDR(glm::ivec3);
    SET_UNIFORM_HDR(glm::ivec4);
    SET_UNIFORM_HDR(gl::GLuint);
    SET_UNIFORM_HDR(glm::uvec2);
    SET_UNIFORM_HDR(glm::uvec3);
    SET_UNIFORM_HDR(glm::uvec4);
    SET_UNIFORM_HDR(glm::mat2);
    SET_UNIFORM_HDR(glm::mat3);
    SET_UNIFORM_HDR(glm::mat4);
};
