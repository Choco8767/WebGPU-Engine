#pragma once

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class Adapter {
public:
    Adapter() = default;
    explicit Adapter(WGPUInstance instance);
    ~Adapter();

    Adapter(const Adapter &) = delete;
    Adapter &operator=(const Adapter &) = delete;

    Adapter(Adapter &&other) noexcept;
    Adapter &operator=(Adapter &&other) noexcept;

    void Destroy();

    // Getters
    WGPUAdapter GetHandle() { return m_handle; }

private:
    WGPUAdapter m_handle { nullptr };
};

}
