#pragma once

#include <glbinding/gl/types.h>

class Shader
{
private:
    gl::GLuint m_handle;
    Shader(gl::GLuint handle);

public:
    static Shader read_glsl(const char* src_path, gl::GLenum shader_type);
    Shader(Shader&& other) noexcept;
    ~Shader() noexcept;
    gl::GLuint handle() const;
};
