#pragma once

#include <glm/vec2.hpp>

#include "Event/ListenerHandle.hpp"

namespace Engine::Event {
struct EventPoller;
}

namespace Engine::Input {

class Input {
public:
    Input(Engine::Event::EventPoller &eventPoller);
    ~Input();

    void BeginFrame();

    // Getters
    bool GetLeftMouseButtonDown() const { return m_leftMouseButtonDown; }
    bool GetMiddleMouseButtonDown() const { return m_middleMouseButtonDown; }
    bool GetRightMouseButtonDown() const { return m_rightMouseButtonDown; }
    bool GetExtraMouseButton1Down() const { return m_extraMouseButton1Down; }
    bool GetExtraMouseButton2Down() const { return m_extraMouseButton2Down; }

    glm::vec2 GetMousePosition() const { return m_mousePosition; }
    glm::vec2 GetRelativeMousePosition() const { return m_mouseRelative; }

private:
    Engine::Event::EventPoller &m_eventPoller;

    void SetMouseButtonState(std::uint8_t button, bool pressed) noexcept;

    ListenerHandle m_onMouseButtonDownHandle;
    ListenerHandle m_onMouseButtonUpHandle;
    ListenerHandle m_onMouseMotion;

    bool m_leftMouseButtonDown { false };
    bool m_middleMouseButtonDown { false };
    bool m_rightMouseButtonDown { false };
    bool m_extraMouseButton1Down { false };
    bool m_extraMouseButton2Down { false };

    glm::vec2 m_mousePosition { 0.0f, 0.0f };
    glm::vec2 m_mouseRelative { 0.0f, 0.0f };
};

}
