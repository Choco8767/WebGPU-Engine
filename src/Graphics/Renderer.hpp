#pragma once

#include <glm/glm.hpp>
#include <webgpu/webgpu.h>

#include "Rendering/Pipeline.hpp"
#include "Rendering/PipelineLayout.hpp"

#include "RendererResources.hpp"
#include "Rendering/RenderPass.hpp"
#include "Rendering/Swapchain.hpp"
#include "Resources/BindGroup.hpp"
#include "Resources/BindGroupLayout.hpp"
#include "Resources/Texture.hpp"

#include "ECS/Components/MeshComponent.hpp"

namespace Engine::Graphics {

struct Device;
struct Queue;
struct Surface;

class Renderer {
public:
    Renderer(Device &device, Queue &queue);
    ~Renderer();

    bool Init();
    void Render(
        const glm::mat4 *modelViewProjections,
        int count,
        Surface &surface,
        int width, int height);

    void Resize(int width, int height);

private:
    Device &m_device;
    Queue &m_queue;

    RendererResources m_resources {};
    MeshComponent m_mesh {};

    PipelineLayout m_pipelineLayout {};
    Pipeline m_pipeline {};
    BindGroupLayout m_bindGroupLayout {};
    BindGroup m_bindGroup {};

    Swapchain m_swapchain {};
    RenderPass m_renderPass {};
    Texture m_depthTexture {};
    int m_width { 0 }, m_height { 0 };
};

}
