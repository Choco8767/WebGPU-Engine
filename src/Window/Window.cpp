#include "Window.hpp"

#include <SDL3/SDL_video.h>
#include <cstddef>
#include <format>
#include <stdexcept>

#include <SDL3/SDL.h>

#include "Event/EventPoller.hpp"

namespace Engine::Window {

namespace {
    std::size_t s_windowCount = 0;
}

Window::Window(Engine::Event::EventPoller &eventPoller, std::string_view title, int width, int height)
    : m_eventPoller(eventPoller)
{
    m_handle = SDL_CreateWindow(title.data(), width, height, SDL_WINDOW_RESIZABLE);
    if (!m_handle) {
        throw std::runtime_error(std::format("'SDL_CreateWindow' Failed: {}", SDL_GetError()));
    }

#if defined(SDL_PLATFORM_MACOS)
    m_metalView = SDL_Metal_CreateView(m_handle);
    if (!m_metalView)
        throw std::runtime_error(std::format("'SDL_Metal_CreateView' Failed: {}", SDL_GetError()));
#endif

    s_windowCount++;

    m_size = glm::vec2(width, height);
    m_eventPoller.AddOnWindowResized([this](glm::vec2 size) {
        m_size = size;
    });
}

Window::~Window()
{
    Destroy();
}

void Window::Destroy()
{
    if (m_handle) {
        SDL_DestroyWindow(m_handle);
        m_handle = nullptr;
    }
#if defined(SDL_PLATFORM_MACOS)
    if (m_metalView)
        SDL_Metal_DestroyView(m_metalView);
#endif
}

bool Window::GetRelativeMouseMode() const { return SDL_GetWindowRelativeMouseMode(m_handle); }
void Window::SetRelativeMouseMode(bool enabled) { SDL_SetWindowRelativeMouseMode(m_handle, enabled); }

}
