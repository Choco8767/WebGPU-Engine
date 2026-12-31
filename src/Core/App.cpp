#include "App.hpp"

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <thread>

#include "ECS/Components/BoundaryComponent.hpp"
#include "ECS/Components/CameraComponent.hpp"
#include "ECS/Components/RenderInstanceComponent.hpp"
#include "ECS/Components/TransformComponent.hpp"
#include "ECS/Components/VelocityComponent.hpp"
#include "ECS/Scene.hpp"
#include "ECS/Systems/BoundingSystem.hpp"
#include "ECS/Systems/CameraSystem.hpp"
#include "ECS/Systems/MoveSystem.hpp"

void RegisterComponents(flecs::world &world)
{
    world.component<TransformComponent>();
    world.component<VelocityComponent>();
    world.component<BoundaryComponent>();
    world.component<RenderInstanceComponent>();
    world.component<CameraComponent>();
    world.component<TransformComponent>();
}

App::App(int argc, char *argv[])
    : m_sdlContext()
    , m_event()
    , m_window(m_event, WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT)
    , m_input(m_event)
    , m_graphicsContext(m_window)
    , m_graphicsRenderer(m_graphicsContext.GetDevice(), m_graphicsContext.GetQueue())
    , m_modelViewProjections(ENTITY_COUNT)
{
    m_graphicsContext.ConfigureSurface(m_width, m_height);

    if (!m_graphicsRenderer.Init())
        throw std::runtime_error("Renderer Initialization Failed.");

    RegisterComponents(m_world);
    RegisterBoundingSystem(m_world);
    RegisterMoveSystem(m_world);
    RegisterCameraSystem(m_world, m_window, m_input);

    SpawnEntities(m_world, ENTITY_COUNT);
    std::cout << "Spawned " << ENTITY_COUNT << " Engine Entities.\n";

    m_cameraEntity = m_world.entity();
    m_cameraEntity.set<CameraComponent>({});

    TransformComponent cameraTransform;
    cameraTransform.position = { 0.0f, 0.0f, 0.0f };
    cameraTransform.rotation = { 0.0f, 0.0f, 0.0f };

    m_cameraEntity.set<TransformComponent>(cameraTransform);
}

void App::Run()
{
    const std::chrono::duration<float> targetFrameTime(1.0f / TARGET_FPS);
    auto frameStart = std::chrono::steady_clock::now();

    while (m_event.IsRunning()) {
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<float> elapsed = now - frameStart;

        if (elapsed < targetFrameTime) {
            auto remaining = targetFrameTime - elapsed;
            if (remaining > std::chrono::milliseconds(1))
                std::this_thread::sleep_for(remaining - std::chrono::microseconds(500));
            while (std::chrono::steady_clock::now() - frameStart < targetFrameTime)
                std::this_thread::yield();
        }

        frameStart = std::chrono::steady_clock::now();
        float deltaTime = m_clock.Tick();

        m_input.BeginFrame();
        m_event.PollEvents(m_window.GetHandle());

        m_world.progress(deltaTime);

        const auto &camera = m_cameraEntity.get<CameraComponent>();
        auto &cameraTransform = m_cameraEntity.get_mut<TransformComponent>();
        cameraTransform.UpdateVectors();

        int entityCount = 0;
        m_world.query<const TransformComponent, const RenderInstanceComponent>()
            .each([&](const TransformComponent &transform, const RenderInstanceComponent &) {
                m_modelViewProjections[entityCount++] = camera.projMatrix * camera.viewMatrix * transform.GetModelMatrix();
            });

        m_graphicsRenderer.Render(
            m_modelViewProjections.data(),
            entityCount,
            m_graphicsContext.GetSurface(),
            m_width, m_height);
    }

    std::cout << "Shutting Down...\n";
}
