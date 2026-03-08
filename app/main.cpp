#include <glbinding/gl/bitfield.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/gl.h>
#include <glbinding/glbinding.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <stdexcept>
#include <print>

using namespace gl;

class Renderer
{
private:
    GLFWwindow* m_window;

    static void framebuffer_size_callback(GLFWwindow*, int width, int height)
    {
        glViewport(0, 0, width, height);
    }

    static void process_input(GLFWwindow* window)
    {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }
    }

public:
    Renderer()
    {
        glfwInit();
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_window = glfwCreateWindow(800, 600, "window", nullptr, nullptr);
        if (m_window == nullptr)
        {
            glfwTerminate();
            throw std::runtime_error("Error: failed to create GLFW window");
        }

        glfwMakeContextCurrent(m_window);
        glbinding::initialize(glfwGetProcAddress);

        glViewport(0, 0, 800, 600);
        glfwSetFramebufferSizeCallback(m_window, framebuffer_size_callback);
    }

    ~Renderer()
    {
        glfwTerminate();
    }

    void run()
    {
        while(!glfwWindowShouldClose(m_window))
        {
            process_input(m_window);

            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            glfwSwapBuffers(m_window);
            glfwPollEvents();
        }
    }
};

int main()
{
    Renderer renderer;

    try
    {
        renderer.run();
    }
    catch (std::exception& e)
    {
        std::println("Uncaught exception:\n{}", e.what());
    }

    return 0;
}
