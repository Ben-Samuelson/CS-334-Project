#pragma once

#include <glbinding/gl/types.h>

class Shader
{
private:
    const gl::GLuint m_handle;
    Shader(gl::GLuint handle);

public:
    static Shader read_glsl(const char* src_path, gl::GLenum shader_type);
    ~Shader();
    gl::GLuint handle();
};
