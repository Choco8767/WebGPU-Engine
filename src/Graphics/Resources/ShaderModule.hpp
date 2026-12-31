#pragma once

#include <string>

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class ShaderModule {
public:
    ShaderModule() = default;
    explicit ShaderModule(WGPUDevice device, const char *label, const std::string &wgsl);
    ~ShaderModule();

    ShaderModule(const ShaderModule &) = delete;
    ShaderModule &operator=(const ShaderModule &) = delete;

    ShaderModule(ShaderModule &&other) noexcept;
    ShaderModule &operator=(ShaderModule &&other) noexcept;

    void Destroy();

    // Getters
    WGPUShaderModule GetHandle() { return m_handle; }

private:
    WGPUShaderModule m_handle { nullptr };
};

}
