#pragma once

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class Instance {
public:
    Instance();
    ~Instance();

    Instance(const Instance &) = delete;
    Instance &operator=(const Instance &) = delete;

    Instance(Instance &&other) noexcept;
    Instance &operator=(Instance &&other) noexcept;

    void Destroy();

    // Getters
    WGPUInstance GetHandle() { return m_handle; }

private:
    WGPUInstance m_handle { nullptr };
};

}
