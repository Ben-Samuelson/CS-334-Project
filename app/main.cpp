#include <glbinding/gl/bitfield.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/gl.h>
#include <glbinding/glbinding.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "shader_program.h"

#include <stdexcept>
#include <print>
#include <memory>
#include <vector>
#include <utility>

using namespace gl;

class Renderer
{
public:
    // CONFIG

    static constexpr int window_width = 800;
    static constexpr int window_height = 600;
    static constexpr const char* window_title = "fractal renderer";

    static constexpr int exit_key = GLFW_KEY_ESCAPE;





private:
    static constexpr float m_quad_vertices[] = {
        -1.0f, -1.0f, 0.0f,
         1.0f, -1.0f, 0.0f,
         1.0f,  1.0f, 0.0f,
        -1.0f,  1.0f, 0.0f
    };

    static constexpr GLuint m_indices[] = {
        0, 1, 3, 
        1, 2, 3
    };

    GLFWwindow* m_window;
    GLuint m_vbo;
    GLuint m_vao;
    GLuint m_ebo;
    std::unique_ptr<ShaderProgram> m_program;

    static void framebuffer_size_callback(GLFWwindow*, int width, int height)
    {
        glViewport(0, 0, width, height);
    }

    static void process_input(GLFWwindow* window)
    {
        if (glfwGetKey(window, exit_key) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }
    }

public:
    Renderer()
        : m_program(nullptr)
    {
        glfwInit();
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_window = glfwCreateWindow(window_width, window_height, window_title, nullptr, nullptr);
        if (m_window == nullptr)
        {
            glfwTerminate();
            throw std::runtime_error("Error: failed to create GLFW window");
        }

        glfwMakeContextCurrent(m_window);
        glbinding::initialize(glfwGetProcAddress);

        glViewport(0, 0, window_width, window_height);
        glfwSetFramebufferSizeCallback(m_window, framebuffer_size_callback);

        glGenVertexArrays(1, &m_vao);
        glGenBuffers(1, &m_vbo);
        glGenBuffers(1, &m_ebo);

        glBindVertexArray(m_vao);

        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(m_quad_vertices), m_quad_vertices, GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(m_indices), m_indices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
        glEnableVertexAttribArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        Shader vertex = Shader::read_glsl("shader/vertex.glsl", GL_VERTEX_SHADER);
        Shader fragment = Shader::read_glsl("shader/fragment.glsl", GL_FRAGMENT_SHADER);

        std::vector<Shader> shader_list;
        shader_list.push_back(std::move(vertex));
        shader_list.push_back(std::move(fragment));

        m_program = std::make_unique<ShaderProgram>(shader_list);
    }

    void run()
    {
        while(!glfwWindowShouldClose(m_window))
        {
            process_input(m_window);

            glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            m_program->use();

            glm::ivec4 viewport;
            glGetIntegerv(GL_VIEWPORT, glm::value_ptr(viewport));

            m_program->set_uniform("u_resolution", glm::ivec2(viewport.z, viewport.w)); 
            m_program->set_uniform("u_fov", 90.0f);
            m_program->set_uniform("u_threshold", 0.001f);
            m_program->set_uniform("u_max_iter", 10);

            glBindVertexArray(m_vao);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

            glfwSwapBuffers(m_window);
            glfwPollEvents();
        }
    }

    ~Renderer()
    {
        m_program.reset();
        glDeleteBuffers(1, &m_vbo);
        glDeleteVertexArrays(1, &m_vao);
        glfwTerminate();
    }
};

int main()
{
    try
    {
        Renderer renderer; 
        renderer.run();
    }
    catch (std::exception& e)
    {
        std::println("Uncaught exception:\n{}", e.what());
    }

    return 0;
}
