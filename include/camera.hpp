#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace {
    const glm::vec3 up_default { 0.0f, 1.0f, 0.0f };
    const glm::vec3 pos_default { 0.0 };
    const float yaw_default { -90.0f };
    const float pitch_default { 0.0f };
}

struct Camera
{
    glm::vec3 pos;
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 world_up;

    float yaw;
    float pitch;

    float mov_speed;
    float mouse_sensitivity;
    float zoom;

    Camera(glm::vec3 pos = pos_default,
               glm::vec3 up = up_default,
               float yaw = yaw_default,
               float pitch = pitch_default);
    void update_camera_vectors();
    glm::mat4 get_view_matrix();
    void rotate(float dx, float dy);
};
