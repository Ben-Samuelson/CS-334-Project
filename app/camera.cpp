#include "camera.h"

#include <glm/geometric.hpp>
#include <glm/glm.hpp>

#include <cmath>

Camera::Camera(glm::vec3 pos, float pitch, float yaw)
    : pos(pos),
      m_pitch(pitch),
      m_yaw(yaw)
{
    update_vectors();
}

void Camera::set_pitch(float pitch)
{
    m_pitch = (pitch < MIN_PITCH) ? MIN_PITCH :
              (pitch > MAX_PITCH) ? MAX_PITCH :
               pitch;
    update_vectors();
}

void Camera::set_yaw(float yaw)
{
    m_yaw = fmod((fmod(yaw, 360.0f) + 360.0f), 360.0f);
    update_vectors();
}

float Camera::get_pitch()
{
    return m_pitch;
}

float Camera::get_yaw()
{
    return m_yaw;
}

void Camera::rotate_yaw(float angle)
{
    set_yaw(get_yaw() - angle);
    update_vectors();
}

void Camera::rotate_pitch(float angle)
{
    set_pitch(get_pitch() + angle);
    update_vectors();
}

glm::mat3 Camera::get_camera_matrix()
{
    return glm::mat3(m_right, m_up, -m_front);
}

glm::vec3 Camera::get_move_forward()
{
    glm::vec3 move_forward = m_front;
    move_forward.y = 0.0f;
    return glm::normalize(move_forward);
}

glm::vec3 Camera::get_move_up()
{
    return glm::vec3 {0.0f, 1.0f, 0.0f};
}

glm::vec3 Camera::get_move_right()
{
    glm::vec3 move_right = m_right;
    move_right.y = 0.0f;
    return glm::normalize(move_right);
}

float rad(float deg)
{
    return deg * M_PI / 180.0f;
}

void Camera::update_vectors()
{
    float sin_yaw = std::sin(rad(m_yaw));
    float cos_yaw = std::cos(rad(m_yaw));
    float sin_pitch = std::sin(rad(m_pitch));
    float cos_pitch = std::cos(rad(m_pitch));

    m_front = {-sin_yaw * cos_pitch, sin_pitch, -cos_yaw * cos_pitch};
    m_right = glm::normalize(glm::cross(m_front, glm::vec3(0.0f, 1.0f, 0.0f)));
    m_up = glm::cross(m_right, m_front);
}
