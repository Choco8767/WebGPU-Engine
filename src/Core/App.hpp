#pragma once

#include <vector>

#include <flecs.h>
#include <glm/glm.hpp>

#include "Constants.hpp"

#include "Core/SDLContext.hpp"
#include "Event/EventPoller.hpp"
#include "Graphics/Context/Context.hpp"
#include "Graphics/Renderer.hpp"
#include "Input/Input.hpp"
#include "Time/Clock.hpp"
#include "Window/Window.hpp"

class App {
public:
    App(int argc, char *argv[]);
    ~App() = default;

    App(const App &) = delete;
    App &operator=(const App &) = delete;

    void Run();

private:
    SDLContext m_sdlContext;
    Engine::Event::EventPoller m_event;
    Engine::Window::Window m_window;
    Engine::Input::Input m_input;
    Engine::Time::Clock m_clock;
    Engine::Graphics::Context m_graphicsContext;
    Engine::Graphics::Renderer m_graphicsRenderer;

    flecs::world m_world;

    std::vector<glm::mat4> m_modelViewProjections;

    int m_width = WINDOW_WIDTH;
    int m_height = WINDOW_HEIGHT;

    flecs::entity m_cameraEntity;
};
