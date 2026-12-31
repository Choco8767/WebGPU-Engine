#pragma once

#include <cstdint>

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class RenderPass {
public:
    RenderPass() = default;
    ~RenderPass();

    RenderPass(const RenderPass &) = delete;
    RenderPass &operator=(const RenderPass &) = delete;

    RenderPass(RenderPass &&other) noexcept;
    RenderPass &operator=(RenderPass &&other) noexcept;

    void Destroy();

    bool Begin(
        WGPUCommandEncoder commandEncoder,
        WGPUTextureView colorView,
        WGPUTextureView depthView,
        WGPUColor clearColor = { 0.0f, 0.0f, 0.0f, 1.0f });
    void End();

    void SetPipeline(WGPURenderPipeline pipeline);
    void SetVertexBuffer(uint32_t slot, WGPUBuffer buffer, uint64_t size);
    void SetIndexBuffer(WGPUBuffer buffer, WGPUIndexFormat format, uint64_t size);
    void SetBindGroup(uint32_t group, WGPUBindGroup bindGroup,
        uint32_t dynamicOffsetCount, const uint32_t *dynamicOffsets);
    void DrawIndexed(uint32_t indexCount);

    // Getters
    WGPURenderPassEncoder GetHandle() { return m_handle; }

private:
    WGPURenderPassEncoder m_handle { nullptr };
};

}
