#pragma once

#include <cstdint>
#include <functional>
#include <vector>

#include <glm/vec2.hpp>

#include "ListenerHandle.hpp"

union SDL_Event;
struct SDL_Window;

namespace Engine::Event {

struct MouseMotionEvent;

class EventPoller {
public:
    using MouseButtonDownCallback = std::function<void(std::uint8_t)>;
    using MouseButtonUpCallback = std::function<void(std::uint8_t)>;
    using MouseMotionCallback = std::function<void(MouseMotionEvent)>;
    using WindowResizedCallback = std::function<void(glm::vec2)>;

    void PollEvents(SDL_Window *window = nullptr);

    ListenerHandle AddOnMouseButtonDown(MouseButtonDownCallback callback) { return AddListener(m_onMouseButtonDownListeners, callback); }
    ListenerHandle AddOnMouseButtonUp(MouseButtonUpCallback callback) { return AddListener(m_onMouseButtonUpListeners, callback); }
    ListenerHandle AddOnMouseMotion(MouseMotionCallback callback) { return AddListener(m_onMouseMotionListeners, callback); }
    ListenerHandle AddOnWindowResized(WindowResizedCallback callback) { return AddListener(m_onWindowResizedListeners, callback); }

    bool RemoveListener(ListenerHandle handle);
    bool IsRunning() const noexcept { return m_isRunning; }

private:
    template <typename T>
    struct ListenerEntry {
        ListenerHandle handle;
        T callback;
    };

    template <typename T>
    ListenerHandle AddListener(std::vector<ListenerEntry<T>> &listeners, T callback);

    template <typename T>
    static bool RemoveFromList(std::vector<ListenerEntry<T>> &listeners, ListenerHandle handle);

    template <typename T, typename... Args>
    static void Emit(const std::vector<ListenerEntry<T>> &listeners, Args &&...args);

    std::uint32_t AllocateHandleId() noexcept;
    void ProcessEvent(SDL_Window *window, const SDL_Event &event);

    std::uint32_t m_nextId { 1 };
    bool m_isRunning { true };

    std::vector<ListenerEntry<MouseButtonDownCallback>> m_onMouseButtonDownListeners;
    std::vector<ListenerEntry<MouseButtonUpCallback>> m_onMouseButtonUpListeners;
    std::vector<ListenerEntry<MouseMotionCallback>> m_onMouseMotionListeners;
    std::vector<ListenerEntry<WindowResizedCallback>> m_onWindowResizedListeners;
};

}

#include "EventPoller.inl"
