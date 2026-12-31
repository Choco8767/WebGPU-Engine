#pragma once

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class Device {
public:
    Device() = default;
    explicit Device(WGPUAdapter adapter, WGPUInstance instance);
    ~Device();

    Device(const Device &) = delete;
    Device &operator=(const Device &) = delete;

    Device(Device &&other) noexcept;
    Device &operator=(Device &&other) noexcept;

    void Destroy();

    // Getters
    WGPUDevice GetHandle() { return m_handle; }

private:
    WGPUDevice m_handle { nullptr };
};

}
