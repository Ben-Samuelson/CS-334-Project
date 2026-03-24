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
#include "camera.h"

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

    static constexpr int window_width = 1920;
    static constexpr int window_height = 1080;
    static constexpr const char* window_title = "fractal renderer";

    float cam_speed = 4.5f;
    float sensitivity = 0.05f;
    float fov = 90.0f;

    int exit_key =    GLFW_KEY_ESCAPE;
    int forward_key = GLFW_KEY_W;
    int left_key =    GLFW_KEY_A;
    int right_key =   GLFW_KEY_D;
    int back_key =    GLFW_KEY_S;
    int up_key =      GLFW_KEY_SPACE;
    int down_key =    GLFW_KEY_LEFT_CONTROL;
    int sprint_key =  GLFW_KEY_LEFT_SHIFT;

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
    // TODO: fix this program
    std::unique_ptr<ShaderProgram> m_program;
    Camera m_cam;

    static void mouse_callback(GLFWwindow* window, double x, double y)
    {
        static float prev_x = x;
        static float prev_y = y;

        float delta_x = x - prev_x;
        float delta_y = -(y - prev_y);

        prev_x = x;
        prev_y = y;

        Renderer& renderer = *static_cast<Renderer*>(glfwGetWindowUserPointer(window));
        Camera& cam = renderer.m_cam;
        cam.rotate_yaw(delta_x * renderer.sensitivity);
        cam.rotate_pitch(delta_y * renderer.sensitivity);
    }

    bool check_key(int key)
    {
        return glfwGetKey(m_window, key) == GLFW_PRESS;
    }

    void process_input(float delta_time)
    {
        float dist = cam_speed * delta_time;

        if (check_key(sprint_key))
        {
            dist *= 2;
        }

        if (check_key(exit_key))
        {
            glfwSetWindowShouldClose(m_window, true);
        }
        if (check_key(forward_key))
        {
            m_cam.pos += dist * m_cam.get_move_forward();
        }
        if (check_key(left_key))
        {
            m_cam.pos -= dist * m_cam.get_move_right();
        }
        if (check_key(right_key))
        {
            m_cam.pos += dist * m_cam.get_move_right();
        }
        if (check_key(back_key))
        {
            m_cam.pos -= dist * m_cam.get_move_forward();
        }
        if (check_key(up_key))
        {
            m_cam.pos += dist * m_cam.get_move_up();
        }
        if (check_key(down_key))
        {
            m_cam.pos -= dist * m_cam.get_move_up();
        }
    }

public:
    Renderer()
        : m_program(nullptr),
          m_cam(glm::vec3(0.0f), 0.0f, 0.0f)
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
        glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        glfwSetWindowUserPointer(m_window, static_cast<void*>(this));
        glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow*, int width, int height) {
            glViewport(0, 0, width, height);
        });
        glfwSetCursorPosCallback(m_window, mouse_callback);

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
        float delta_time = 0.0f;
        float last_frame = 0.0f;
        while(!glfwWindowShouldClose(m_window))
        {
            float current_frame = glfwGetTime();
            delta_time = current_frame - last_frame;
            last_frame = current_frame;

            process_input(delta_time);

            glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            m_program->use();

            glm::ivec4 viewport;
            glGetIntegerv(GL_VIEWPORT, glm::value_ptr(viewport));

            m_program->set_uniform("u_res", glm::ivec2(viewport.z, viewport.w)); 
            m_program->set_uniform("u_fov", fov);
            m_program->set_uniform("u_pos", m_cam.pos);
            m_program->set_uniform("u_cam_mat", m_cam.get_camera_matrix());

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
