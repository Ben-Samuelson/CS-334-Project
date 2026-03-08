#include "shader_program.h"

#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <glbinding/gl/types.h>
#include <glbinding/gl/gl.h>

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

#define SET_UNIFORM(type, glUniform) \
void ShaderProgram::set_uniform(const char* variable, type value) \
{ \
    GLint var_location = glGetUniformLocation(m_handle, variable); \
    glUniform(var_location, value); \
}

SET_UNIFORM(float, glUniform1f)
SET_UNIFORM(int, glUniform1i)
