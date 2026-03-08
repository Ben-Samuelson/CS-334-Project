#include "shader.h"

#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <glbinding/gl/types.h>
#include <glbinding/gl/gl.h>

#include <fstream>
#include <sstream>
#include <string>

using namespace gl;

Shader::Shader(GLuint handle)
    : m_handle(handle)
{
}

Shader::Shader(Shader&& other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = 0;
}

Shader::~Shader() noexcept
{
    glDeleteShader(m_handle);
}

Shader Shader::read_glsl(const char* src_path, GLenum shader_type)
{
    std::ifstream src_file;
    src_file.open(src_path);

    if (!src_file)
    {
        throw std::runtime_error(std::format("Error: Failed to open shader source {}", src_path));
    }

    std::ostringstream src_stream;
    src_stream << src_file.rdbuf();
    std::string src_string = src_stream.str();
    const char* src_ptr = src_string.c_str();

    GLuint handle = glCreateShader(shader_type);
    glShaderSource(handle, 1, &src_ptr, nullptr);
    glCompileShader(handle);

    GLint success;
    glGetShaderiv(handle, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        GLint info_log_length;
        glGetShaderiv(handle, GL_INFO_LOG_LENGTH, &info_log_length);
        std::string info_log(info_log_length, '\0');
        glGetShaderInfoLog(handle, info_log_length, nullptr, info_log.data());

        throw std::runtime_error(info_log);
    }

    return Shader(handle);
}

gl::GLuint Shader::handle() const
{
    return m_handle;
}
