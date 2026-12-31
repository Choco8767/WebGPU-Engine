set(SOURCE_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"

    # Core
    "${CMAKE_CURRENT_SOURCE_DIR}/Core/App.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Core/Utils.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Core/SDLContext.cpp"

    # Events
    "${CMAKE_CURRENT_SOURCE_DIR}/Event/EventPoller.cpp"

    # Input
    "${CMAKE_CURRENT_SOURCE_DIR}/Input/Input.cpp"

    # Time
    "${CMAKE_CURRENT_SOURCE_DIR}/Time/Clock.cpp"

    # Window
    "${CMAKE_CURRENT_SOURCE_DIR}/Window/Window.cpp"

    # Assets
    "${CMAKE_CURRENT_SOURCE_DIR}/Assets/AssetFactory.cpp"

    # Graphics Context
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Context/Context.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Context/Adapter.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Context/Device.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Context/Instance.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Context/Queue.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Context/Surface.cpp"

    # Graphics Primitives
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Primitives/Cube.cpp"

    # Graphics Objects
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Commands/CommandBuffer.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Commands/CommandEncoder.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Resources/BindGroup.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Resources/BindGroupLayout.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Resources/Buffer.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Resources/ShaderModule.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Resources/Texture.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Renderer.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Rendering/RenderPass.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Rendering/Swapchain.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Rendering/Pipeline.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/Rendering/PipelineLayout.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/FallbackShaders.cpp"

    # ECS Scene
    "${CMAKE_CURRENT_SOURCE_DIR}/ECS/Scene.cpp"

    # ECS Systems
    "${CMAKE_CURRENT_SOURCE_DIR}/ECS/Systems/BoundingSystem.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/ECS/Systems/CameraSystem.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/ECS/Systems/MoveSystem.cpp"
)
