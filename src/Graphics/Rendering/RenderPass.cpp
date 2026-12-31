#include "RenderPass.hpp"

#include "../Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

RenderPass::~RenderPass()
{
    Destroy();
}

RenderPass::RenderPass(RenderPass &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

RenderPass &RenderPass::operator=(RenderPass &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void RenderPass::Destroy()
{
    if (m_handle) {
        wgpuRenderPassEncoderRelease(m_handle);
        m_handle = nullptr;
    }
}

bool RenderPass::Begin(
    WGPUCommandEncoder commandEncoder,
    WGPUTextureView colorView,
    WGPUTextureView depthView,
    WGPUColor clearColor)
{
    Destroy();

    WGPURenderPassColorAttachment colorAttachment {};
    colorAttachment.view = colorView;
    colorAttachment.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
    colorAttachment.loadOp = WGPULoadOp_Clear;
    colorAttachment.storeOp = WGPUStoreOp_Store;
    colorAttachment.clearValue = clearColor;

    WGPURenderPassDepthStencilAttachment depthAttachment {};
    depthAttachment.view = depthView;
    depthAttachment.depthLoadOp = WGPULoadOp_Clear;
    depthAttachment.depthStoreOp = WGPUStoreOp_Store;
    depthAttachment.depthClearValue = 1.0f;
    depthAttachment.stencilLoadOp = WGPULoadOp_Undefined;
    depthAttachment.stencilStoreOp = WGPUStoreOp_Undefined;
    depthAttachment.stencilReadOnly = true;

    WGPURenderPassDescriptor descriptor {};
    descriptor.label = StringViewToWGPUStringView("Main RenderPass");
    descriptor.colorAttachmentCount = 1;
    descriptor.colorAttachments = &colorAttachment;
    descriptor.depthStencilAttachment = &depthAttachment;

    m_handle = wgpuCommandEncoderBeginRenderPass(commandEncoder, &descriptor);
    return m_handle != nullptr;
}

void RenderPass::End()
{
    if (m_handle) {
        wgpuRenderPassEncoderEnd(m_handle);
        Destroy();
    }
}

void RenderPass::SetPipeline(WGPURenderPipeline pipeline)
{
    if (m_handle)
        wgpuRenderPassEncoderSetPipeline(m_handle, pipeline);
}

void RenderPass::SetVertexBuffer(uint32_t slot, WGPUBuffer buffer, uint64_t size)
{
    if (m_handle)
        wgpuRenderPassEncoderSetVertexBuffer(m_handle, slot, buffer, 0, size);
}

void RenderPass::SetIndexBuffer(WGPUBuffer buffer, WGPUIndexFormat format, uint64_t size)
{
    if (m_handle)
        wgpuRenderPassEncoderSetIndexBuffer(m_handle, buffer, format, 0, size);
}

void RenderPass::SetBindGroup(uint32_t group, WGPUBindGroup bindGroup,
    uint32_t dynamicOffsetCount, const uint32_t *dynamicOffsets)
{
    if (m_handle)
        wgpuRenderPassEncoderSetBindGroup(m_handle, group, bindGroup,
            dynamicOffsetCount, dynamicOffsets);
}

void RenderPass::DrawIndexed(uint32_t indexCount)
{
    if (m_handle)
        wgpuRenderPassEncoderDrawIndexed(m_handle, indexCount, 1, 0, 0, 0);
}

}
