#pragma once

#include <flecs.h>

namespace Engine::Window {
class Window;
}

namespace Engine::Input {
class Input;
}

void RegisterCameraSystem(
    flecs::world &world,
    Engine::Window::Window &window,
    const Engine::Input::Input &input);
