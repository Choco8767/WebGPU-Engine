#pragma once

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class Pipeline {
public:
    Pipeline() = default;
    explicit Pipeline(WGPUDevice device, WGPUPipelineLayout layout,
        WGPUShaderModule vertexShaderModule, WGPUShaderModule fragmentShaderModule);
    ~Pipeline();

    Pipeline(const Pipeline &) = delete;
    Pipeline &operator=(const Pipeline &) = delete;

    Pipeline(Pipeline &&other) noexcept;
    Pipeline &operator=(Pipeline &&other) noexcept;

    void Destroy();

    // Getters
    WGPURenderPipeline GetHandle() { return m_handle; }

private:
    WGPURenderPipeline m_handle { nullptr };
};

}
