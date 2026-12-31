#include "CameraSystem.hpp"

#include <SDL3/SDL.h>
#include <glm/gtc/matrix_transform.hpp>

#include "ECS/Components/CameraComponent.hpp"
#include "ECS/Components/TransformComponent.hpp"
#include "Input/Input.hpp"
#include "Window/Window.hpp"

namespace {

void HandleKeyboardMovement(
    CameraComponent &camera,
    TransformComponent &transform,
    float deltaTime)
{
    const bool *keys = SDL_GetKeyboardState(nullptr);

    int moveRight = keys[SDL_SCANCODE_D] - keys[SDL_SCANCODE_A];
    int moveUp = keys[SDL_SCANCODE_E] - keys[SDL_SCANCODE_Q];
    int moveForward = keys[SDL_SCANCODE_W] - keys[SDL_SCANCODE_S];

    if (moveForward == 0 && moveRight == 0 && moveUp == 0)
        return;

    glm::vec3 inputVector(
        static_cast<float>(moveRight),
        static_cast<float>(moveUp),
        static_cast<float>(moveForward));
    inputVector = glm::normalize(inputVector);

    float speed = camera.moveSpeed * deltaTime;

    glm::vec3 moveVector = transform.right * inputVector.x * speed
        + transform.up * inputVector.y * speed
        + transform.forward * inputVector.z * speed;

    transform.position += moveVector;
}

void HandleMouseLook(
    CameraComponent &camera,
    TransformComponent &transform,
    Engine::Window::Window &window,
    const Engine::Input::Input &input,
    float deltaTime)
{
    bool lockMouse = input.GetLeftMouseButtonDown();
    window.SetRelativeMouseMode(lockMouse);

    if (!window.GetRelativeMouseMode())
        return;

    glm::vec2 mouseDelta = input.GetRelativeMousePosition();

    if (mouseDelta.x == 0 && mouseDelta.y == 0)
        return;

    glm::vec2 windowSize = window.GetSize();
    glm::vec2 delta(
        mouseDelta.y / windowSize.y,
        mouseDelta.x / windowSize.x);

    float speed = camera.sensitivity * deltaTime;
    transform.rotation += glm::vec3(-delta.x, delta.y, 0.0f) * speed;

    if (transform.rotation.x > 89.0f)
        transform.rotation.x = 89.0f;
    else if (transform.rotation.x < -89.0f)
        transform.rotation.x = -89.0f;

    transform.UpdateVectors();
}

void HandleMatrices(
    CameraComponent &camera,
    TransformComponent &transform,
    const Engine::Window::Window &window)
{
    camera.viewMatrix = transform.GetViewMatrix();

    glm::vec2 windowSize = window.GetSize();
    float aspectRatio = windowSize.x / windowSize.y;

    camera.projMatrix = glm::perspective(
        glm::radians(camera.fovDegrees),
        aspectRatio,
        camera.nearPlane,
        camera.farPlane);
}

}

void RegisterCameraSystem(
    flecs::world &world,
    Engine::Window::Window &window,
    const Engine::Input::Input &input)
{
    world.system<CameraComponent, TransformComponent>("Camera")
        .each([&window, &input](
                  flecs::entity entity,
                  CameraComponent &camera,
                  TransformComponent &transform) {
            float deltaTime = entity.world().delta_time();

            HandleKeyboardMovement(camera, transform, deltaTime);
            HandleMouseLook(camera, transform, window, input, deltaTime);
            HandleMatrices(camera, transform, window);
        });
}
