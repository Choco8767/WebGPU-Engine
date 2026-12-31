#pragma once

#include <string_view>

#include <glm/vec2.hpp>
#if defined(SDL_PLATFORM_MACOS)
#include <SDL3/SDL_metal.h>
#endif

#include "Event/ListenerHandle.hpp"

struct SDL_Window;

namespace Engine::Event {
struct EventPoller;
}

namespace Engine::Window {

class Window {
public:
    Window(Engine::Event::EventPoller &eventPoller, std::string_view title, int width, int height);
    ~Window();

    Window(const Window &) = delete;
    Window &operator=(const Window &) = delete;

    Window(Window &&other) = delete;
    Window &operator=(Window &&other) = delete;

    void Destroy();

    // Getters
    SDL_Window *GetHandle() { return m_handle; }
    const SDL_Window *GetHandle() const { return m_handle; }

    glm::vec2 GetSize() const { return m_size; }
    bool GetRelativeMouseMode() const;

    // Setters
    void SetRelativeMouseMode(bool enabled);

private:
    SDL_Window *m_handle { nullptr };
#if defined(SDL_PLATFORM_MACOS)
    SDL_MetalView m_metalView;
#endif

    Engine::Event::EventPoller &m_eventPoller;

    ListenerHandle m_onMouseButtonDownHandle;

    glm::vec2 m_size { 0.0f, 0.0f };
};

}
