#include "EventPoller.hpp"

#include <SDL3/SDL.h>

#include "MouseMotionEvent.hpp"

namespace Engine::Event {

std::uint32_t EventPoller::AllocateHandleId() noexcept
{
    return m_nextId++;
}

bool EventPoller::RemoveListener(ListenerHandle handle)
{
    return RemoveFromList(m_onMouseButtonDownListeners, handle)
        || RemoveFromList(m_onMouseButtonUpListeners, handle)
        || RemoveFromList(m_onMouseMotionListeners, handle)
        || RemoveFromList(m_onWindowResizedListeners, handle);
}

void EventPoller::PollEvents(SDL_Window *window)
{
    SDL_Event event {};
    while (SDL_PollEvent(&event))
        ProcessEvent(window, event);
}

void EventPoller::ProcessEvent(SDL_Window *window, const SDL_Event &event)
{
    switch (event.type) {
    case SDL_EVENT_QUIT:
        m_isRunning = false;
        break;

    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        Emit(m_onMouseButtonDownListeners, event.button.button);
        break;

    case SDL_EVENT_MOUSE_BUTTON_UP:
        Emit(m_onMouseButtonUpListeners, event.button.button);
        break;

    case SDL_EVENT_MOUSE_MOTION: {
        MouseMotionEvent mouseMotionEvent = {
            glm::vec2 { event.motion.x, event.motion.y },
            glm::vec2 { event.motion.xrel, event.motion.yrel }
        };
        Emit(m_onMouseMotionListeners, mouseMotionEvent);
        break;
    }

    case SDL_EVENT_WINDOW_RESIZED:
        if (window == nullptr || event.window.windowID == SDL_GetWindowID(window)) {
            Emit(m_onWindowResizedListeners,
                glm::vec2 { static_cast<float>(event.window.data1), static_cast<float>(event.window.data2) });
        }
        break;

    default:
        break;
    }
}

}
