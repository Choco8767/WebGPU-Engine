#pragma once

#include <cstdint>

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class Buffer {
public:
    Buffer() = default;
    explicit Buffer(WGPUBuffer handle);
    ~Buffer();

    Buffer(const Buffer &) = delete;
    Buffer &operator=(const Buffer &) = delete;

    Buffer(Buffer &&other) noexcept;
    Buffer &operator=(Buffer &&other) noexcept;

    void Destroy();

    // Getters
    WGPUBuffer GetHandle() { return m_handle; }

private:
    WGPUBuffer m_handle { nullptr };
};

Buffer CreateBuffer(WGPUDevice device, WGPUBufferUsage usage,
    const void *data, uint64_t size, const char *label);

Buffer CreateVertexBuffer(WGPUDevice device, const void *data,
    uint64_t size, const char *label);

Buffer CreateIndexBuffer(WGPUDevice device, const void *data,
    uint64_t size, const char *label);

Buffer CreateUniformBuffer(WGPUDevice device, uint64_t size,
    const char *label);

}
