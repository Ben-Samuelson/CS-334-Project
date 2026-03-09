#pragma once

#include <glm/glm.hpp>

class Camera
{
public:
    glm::vec3 pos;

    // 0 yaw is looking down negative z
    Camera(glm::vec3 pos, float pitch, float yaw);

    void set_pitch(float pitch);
    void set_yaw(float yaw);

    float get_pitch();
    float get_yaw();

    void rotate_yaw(float angle);
    void rotate_pitch(float angle);

    glm::mat3 get_camera_matrix();
    glm::vec3 get_move_forward();
    glm::vec3 get_move_up();
    glm::vec3 get_move_right();

private:
    glm::vec3 m_front;
    glm::vec3 m_right;
    glm::vec3 m_up;

    // degrees
    float MIN_PITCH = -89.0f;
    float MAX_PITCH = 89.0f;

    float m_pitch;
    float m_yaw;

    void update_vectors();
};
