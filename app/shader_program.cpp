#include "shader_program.h"

#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <glbinding/gl/types.h>
#include <glbinding/gl/gl.h>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"

#include <vector>
#include <stdexcept>

using namespace gl;

ShaderProgram::ShaderProgram(const std::vector<Shader>& shaders)
{
    m_handle = glCreateProgram();
    for (const Shader& shader : shaders)
    {
        glAttachShader(m_handle, shader.handle());
    }
    glLinkProgram(m_handle);

    GLint success;
    glGetProgramiv(m_handle, GL_LINK_STATUS, &success);
    if (!success)
    {
        GLint info_log_length;
        glGetProgramiv(m_handle, GL_INFO_LOG_LENGTH, &info_log_length);
        std::string info_log(info_log_length, '\0');
        glGetProgramInfoLog(m_handle, info_log_length, nullptr, info_log.data());

        throw std::runtime_error(info_log);
    }
}

ShaderProgram::~ShaderProgram()
{
    glDeleteProgram(m_handle);
}

void ShaderProgram::use()
{
    glUseProgram(m_handle);
}

#define SET_UNIFORM_PRIM(type, glUniform) \
void ShaderProgram::set_uniform(const char* variable, type value) \
{ \
    GLint var_location = glGetUniformLocation(m_handle, variable); \
    glUniform(var_location, value); \
}

#define SET_UNIFORM_GLM(type, glUniform) \
void ShaderProgram::set_uniform(const char* variable, type value) \
{ \
    GLint var_location = glGetUniformLocation(m_handle, variable); \
    glUniform(var_location, 1, glm::value_ptr(value)); \
}


#define SET_UNIFORM_MAT(type, glUniform) \
void ShaderProgram::set_uniform(const char* variable, type value) \
{ \
    GLint var_location = glGetUniformLocation(m_handle, variable); \
    glUniform(var_location, 1, false, glm::value_ptr(value)); \
}

SET_UNIFORM_PRIM(GLfloat, glUniform1f)
SET_UNIFORM_GLM(glm::vec2, glUniform2fv)
SET_UNIFORM_GLM(glm::vec3, glUniform3fv)
SET_UNIFORM_GLM(glm::vec4, glUniform3fv)
SET_UNIFORM_PRIM(GLint, glUniform1i)
SET_UNIFORM_GLM(glm::ivec2, glUniform2iv)
SET_UNIFORM_GLM(glm::ivec3, glUniform3iv)
SET_UNIFORM_GLM(glm::ivec4, glUniform4iv)
SET_UNIFORM_PRIM(GLuint, glUniform1ui)
SET_UNIFORM_GLM(glm::uvec2, glUniform2uiv)
SET_UNIFORM_GLM(glm::uvec3, glUniform3uiv)
SET_UNIFORM_GLM(glm::uvec4, glUniform4uiv)
SET_UNIFORM_MAT(glm::mat2, glUniformMatrix2fv)
SET_UNIFORM_MAT(glm::mat3, glUniformMatrix3fv)
SET_UNIFORM_MAT(glm::mat4, glUniformMatrix4fv)
