#pragma once

#include <glm/vec2.hpp>

namespace Engine::Event {

struct MouseMotionEvent {
    glm::vec2 position { 0.0f, 0.0f };
    glm::vec2 relative { 0.0f, 0.0f };
};

}
