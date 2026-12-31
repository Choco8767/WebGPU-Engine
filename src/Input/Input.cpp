#include "Input.hpp"

#include <SDL3/SDL_mouse.h>

#include "Event/EventPoller.hpp"
#include "Event/MouseMotionEvent.hpp"

namespace Engine::Input {

Input::Input(Engine::Event::EventPoller &eventPoller)
    : m_eventPoller(eventPoller)
{
    m_onMouseButtonDownHandle = m_eventPoller.AddOnMouseButtonDown([this](std::uint8_t button) {
        SetMouseButtonState(button, true);
    });

    m_onMouseButtonUpHandle = m_eventPoller.AddOnMouseButtonUp([this](std::uint8_t button) {
        SetMouseButtonState(button, false);
    });

    m_onMouseMotion = m_eventPoller.AddOnMouseMotion([this](Event::MouseMotionEvent event) {
        m_mousePosition = event.position;
        m_mouseRelative += event.relative;
    });
}

Input::~Input()
{
    m_eventPoller.RemoveListener(m_onMouseButtonDownHandle);
    m_eventPoller.RemoveListener(m_onMouseButtonUpHandle);
    m_eventPoller.RemoveListener(m_onMouseMotion);
}

void Input::BeginFrame()
{
    m_mouseRelative = glm::vec2 { 0.0f, 0.0f };
}

void Input::SetMouseButtonState(std::uint8_t button, bool pressed) noexcept
{
    switch (button) {
    case SDL_BUTTON_LEFT:
        m_leftMouseButtonDown = pressed;
        break;
    case SDL_BUTTON_MIDDLE:
        m_middleMouseButtonDown = pressed;
        break;
    case SDL_BUTTON_RIGHT:
        m_rightMouseButtonDown = pressed;
        break;
    case SDL_BUTTON_X1:
        m_extraMouseButton1Down = pressed;
        break;
    case SDL_BUTTON_X2:
        m_extraMouseButton2Down = pressed;
        break;
    default:
        break;
    }
}

}
