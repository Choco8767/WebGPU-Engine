#pragma once

#include <glm/glm.hpp>

struct CameraComponent {
    float fovDegrees = 76.0f;

    float nearPlane = 0.1f;
    float farPlane = 1000.0f;

    float moveSpeed = 15.0f;
    float sensitivity = 6400.0f;

    bool isPrimary = true;

    glm::mat4 viewMatrix { 1.0f };
    glm::mat4 projMatrix { 1.0f };
};
