#pragma once

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class CommandBuffer {
public:
    CommandBuffer() = default;
    explicit CommandBuffer(WGPUCommandBuffer handle);
    ~CommandBuffer();

    CommandBuffer(const CommandBuffer &) = delete;
    CommandBuffer &operator=(const CommandBuffer &) = delete;

    CommandBuffer(CommandBuffer &&other) noexcept;
    CommandBuffer &operator=(CommandBuffer &&other) noexcept;

    void Destroy();

    void Submit(WGPUQueue queue);

    // Getters
    WGPUCommandBuffer GetHandle() { return m_handle; }

private:
    WGPUCommandBuffer m_handle { nullptr };
};

}
