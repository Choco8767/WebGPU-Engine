#pragma once

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class BindGroupLayout {
public:
    BindGroupLayout() = default;
    explicit BindGroupLayout(WGPUDevice device);
    ~BindGroupLayout();

    BindGroupLayout(const BindGroupLayout &) = delete;
    BindGroupLayout &operator=(const BindGroupLayout &) = delete;

    BindGroupLayout(BindGroupLayout &&other) noexcept;
    BindGroupLayout &operator=(BindGroupLayout &&other) noexcept;

    void Destroy();

    // Getters
    WGPUBindGroupLayout GetHandle() { return m_handle; }

private:
    WGPUBindGroupLayout m_handle { nullptr };
};

}
