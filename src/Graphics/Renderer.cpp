#include "Renderer.hpp"

#include <iostream>

#include <glm/gtc/type_ptr.hpp>

#include "Core/Constants.hpp"
#include "Core/Utils.hpp"

#include "FallbackShaders.hpp"

#include "Commands/CommandBuffer.hpp"
#include "Commands/CommandEncoder.hpp"
#include "Context/Device.hpp"
#include "Context/Queue.hpp"
#include "Context/Surface.hpp"

#include "Rendering/Swapchain.hpp"
#include "Resources/BindGroup.hpp"
#include "Resources/BindGroupLayout.hpp"
#include "Resources/Buffer.hpp"
#include "Resources/ShaderModule.hpp"

#include "Assets/AssetFactory.hpp"
#include "Assets/Mesh.hpp"
#include "Graphics/Primitives/Cube.hpp"

namespace Engine::Graphics {

Renderer::Renderer(Device &device, Queue &queue)
    : m_device(device)
    , m_queue(queue)
{
}

Renderer::~Renderer() = default;

bool Renderer::Init()
{
    Assets::Mesh cubeMesh = CreateCubeMesh();
    m_mesh = Assets::AssetFactory::CreateMeshComponent(m_device, cubeMesh);

    if (!m_mesh.vertices.GetHandle() || !m_mesh.indices.GetHandle())
        return false;

    uint64_t uniformSize = static_cast<uint64_t>(ENTITY_COUNT) * ENTITY_ALIGNMENT;
    m_resources.uniformBuffer = CreateUniformBuffer(m_device.GetHandle(), uniformSize, "MVP UniformBuffer");
    if (!m_resources.uniformBuffer.GetHandle())
        return false;

    std::string vertexShaderSource = LoadTextFile("shaders/vs_sim.wgsl");
    std::string fragmentShaderSource = LoadTextFile("shaders/fs_sim.wgsl");

    if (vertexShaderSource.empty() || fragmentShaderSource.empty()) {
        std::cout << "No WGSL Shader Files Found. Using Fallback Shaders.\n";
        CreateFallbackShaders(vertexShaderSource, fragmentShaderSource);
    }

    m_resources.vertexShaderModule = ShaderModule { m_device.GetHandle(), "VertexShader", vertexShaderSource };
    m_resources.fragmentShaderModule = ShaderModule { m_device.GetHandle(), "FragmentShader", fragmentShaderSource };

    if (!m_resources.vertexShaderModule.GetHandle() || !m_resources.fragmentShaderModule.GetHandle())
        return false;

    m_bindGroupLayout = BindGroupLayout { m_device.GetHandle() };
    if (!m_bindGroupLayout.GetHandle()) {
        std::cerr << "'wgpuDeviceCreateBindGroupLayout' Failed.\n";
        return false;
    }

    m_pipelineLayout = PipelineLayout { m_device.GetHandle(), m_bindGroupLayout.GetHandle() };
    if (!m_pipelineLayout.GetHandle()) {
        std::cerr << "'wgpuDeviceCreatePipelineLayout' Failed.\n";
        return false;
    }

    m_bindGroup = BindGroup { m_device.GetHandle(), m_bindGroupLayout.GetHandle(),
        m_resources.uniformBuffer.GetHandle(), sizeof(glm::mat4) };
    if (!m_bindGroup.GetHandle()) {
        std::cerr << "'wgpuDeviceCreateBindGroup' Failed.\n";
        return false;
    }

    m_pipeline = Pipeline(m_device.GetHandle(), m_pipelineLayout.GetHandle(),
        m_resources.vertexShaderModule.GetHandle(), m_resources.fragmentShaderModule.GetHandle());
    if (!m_pipeline.GetHandle()) {
        std::cerr << "'wgpuDeviceCreateRenderPipeline' Failed.\n";
        return false;
    }

    m_swapchain = Swapchain { WGPUTextureFormat_BGRA8Unorm };
    if (!m_swapchain.GetFormat()) {
        std::cerr << "'wgpuDeviceCreateSwapchain' Failed.\n";
        return false;
    }

    return true;
}

void Renderer::Resize(int width, int height)
{
    if (width != m_width || height != m_height) {
        m_width = width;
        m_height = height;

        TextureDescriptor descriptor {};
        descriptor.label = "Depth Texture";
        descriptor.format = WGPUTextureFormat_Depth24Plus;
        descriptor.usage = WGPUTextureUsage_RenderAttachment;
        descriptor.width = static_cast<uint32_t>(m_width);
        descriptor.height = static_cast<uint32_t>(m_height);
        descriptor.aspect = WGPUTextureAspect_DepthOnly;
        m_depthTexture = Texture(m_device.GetHandle(), descriptor);
    }
}

void Renderer::Render(
    const glm::mat4 *modelViewProjections,
    int count,
    Surface &surface,
    int width, int height)
{
    Resize(width, height);

    for (int i = 0; i < count; ++i) {
        wgpuQueueWriteBuffer(
            m_queue.GetHandle(),
            m_resources.uniformBuffer.GetHandle(),
            static_cast<uint64_t>(i) * ENTITY_ALIGNMENT,
            glm::value_ptr(modelViewProjections[i]), sizeof(glm::mat4));
    }

    if (!m_swapchain.Acquire(surface))
        return;

    CommandEncoder encoder(m_device.GetHandle());

    if (!m_renderPass.Begin(encoder.GetHandle(), m_swapchain.GetView(), m_depthTexture.GetView()))
        return;

    m_renderPass.SetPipeline(m_pipeline.GetHandle());
    m_renderPass.SetVertexBuffer(0, m_mesh.vertices.GetHandle(), m_mesh.vertexBufferSize);
    m_renderPass.SetIndexBuffer(m_mesh.indices.GetHandle(), WGPUIndexFormat_Uint16, m_mesh.indexBufferSize);

    for (int i = 0; i < count; ++i) {
        uint32_t dynamicOffset = static_cast<uint32_t>(i) * ENTITY_ALIGNMENT;
        m_renderPass.SetBindGroup(0, m_bindGroup.GetHandle(), 1, &dynamicOffset);
        m_renderPass.DrawIndexed(m_mesh.indexCount);
    }

    m_renderPass.End();

    CommandBuffer commandBuffer = encoder.Finish();
    commandBuffer.Submit(m_queue.GetHandle());

    m_swapchain.Present(surface);
}

}
