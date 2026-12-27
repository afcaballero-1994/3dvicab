#include "camera.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/trigonometric.hpp"



Camera::Camera(glm::vec3 pos,
               glm::vec3 up,
               float yaw,
               float pitch)
    : front(glm::vec3 { 0.0f, 0.0f, -1.0f }), mov_speed(2.5f), mouse_sensitivity(0.1f), zoom(45.0f)
{
    this->pos = pos;
    world_up = up;
    this->yaw = yaw;
    this->pitch = pitch;
    update_camera_vectors();
}


void Camera::update_camera_vectors()
{
    glm::vec3 f;
    f.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    f.y = sin(glm::radians(pitch));
    f.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(f);

    right = glm::normalize(glm::cross(front, world_up));
    up = glm::normalize(glm::cross(right, front));
}

glm::mat4 Camera::get_view_matrix()
{
    return glm::lookAt(pos, pos + front, up);
}

void Camera::rotate(float dx, float dy)
{
    yaw += dx * mouse_sensitivity;
    pitch = glm::clamp(pitch - dy * mouse_sensitivity, -89.0f, 89.0f);
    update_camera_vectors();
}
