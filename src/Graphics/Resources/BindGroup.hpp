#pragma once

#include <cstdint>

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class BindGroup {
public:
    BindGroup() = default;
    explicit BindGroup(WGPUDevice device, WGPUBindGroupLayout layout,
        WGPUBuffer buffer, uint64_t size);
    ~BindGroup();

    BindGroup(const BindGroup &) = delete;
    BindGroup &operator=(const BindGroup &) = delete;

    BindGroup(BindGroup &&other) noexcept;
    BindGroup &operator=(BindGroup &&other) noexcept;

    void Destroy();

    // Getters
    WGPUBindGroup GetHandle() { return m_handle; }

private:
    WGPUBindGroup m_handle { nullptr };
};

}
