#pragma once

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class PipelineLayout {
public:
    PipelineLayout() = default;
    explicit PipelineLayout(WGPUDevice device, WGPUBindGroupLayout bindGroupLayout);
    ~PipelineLayout();

    PipelineLayout(const PipelineLayout &) = delete;
    PipelineLayout &operator=(const PipelineLayout &) = delete;

    PipelineLayout(PipelineLayout &&other) noexcept;
    PipelineLayout &operator=(PipelineLayout &&other) noexcept;

    void Destroy();

    // Getters
    WGPUPipelineLayout GetHandle() { return m_handle; }

private:
    WGPUPipelineLayout m_handle { nullptr };
};

}
