#pragma once

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class CommandBuffer;

class CommandEncoder {
public:
    CommandEncoder() = default;
    explicit CommandEncoder(WGPUDevice device, const char *label = nullptr);
    ~CommandEncoder();

    CommandEncoder(const CommandEncoder &) = delete;
    CommandEncoder &operator=(const CommandEncoder &) = delete;

    CommandEncoder(CommandEncoder &&other) noexcept;
    CommandEncoder &operator=(CommandEncoder &&other) noexcept;

    void Destroy();

    CommandBuffer Finish(const char *label = nullptr);

    // Getters
    WGPUCommandEncoder GetHandle() { return m_handle; }

private:
    WGPUCommandEncoder m_handle { nullptr };
};

}
