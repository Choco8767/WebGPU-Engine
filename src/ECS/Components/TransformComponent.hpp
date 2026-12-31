#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/quaternion.hpp>

struct TransformComponent {
    glm::vec3 position { 0.0f };
    glm::vec3 rotation { 0.0f };
    glm::vec3 scale { 1.0f };

    glm::vec3 forward { 0.0f, 0.0f, 1.0f };
    glm::vec3 right { 1.0f, 0.0f, 0.0f };
    glm::vec3 up { 0.0f, 1.0f, 0.0f };

    void UpdateVectors()
    {
        forward = glm::normalize(glm::vec3(
            glm::cos(glm::radians(rotation.x)) * glm::cos(glm::radians(rotation.y)),
            glm::sin(glm::radians(rotation.x)),
            glm::cos(glm::radians(rotation.x)) * glm::sin(glm::radians(rotation.y))));

        glm::vec3 worldUp(0.0f, 1.0f, 0.0f);
        right = glm::normalize(glm::cross(forward, worldUp));
        up = glm::normalize(glm::cross(right, forward));
    }

    glm::mat4 GetViewMatrix() const
    {
        return glm::lookAt(position, position + forward, up);
    }

    glm::mat4 GetModelMatrix() const
    {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
        model *= glm::mat4_cast(glm::quat(glm::radians(rotation)));
        model = glm::scale(model, scale);

        return model;
    }
};
