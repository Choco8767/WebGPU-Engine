#include "Buffer.hpp"

#include "Graphics/Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

Buffer::Buffer(WGPUBuffer handle)
    : m_handle(handle)
{
}

Buffer::~Buffer()
{
    Destroy();
}

Buffer::Buffer(Buffer &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

Buffer &Buffer::operator=(Buffer &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void Buffer::Destroy()
{
    if (m_handle) {
        wgpuBufferRelease(m_handle);
        m_handle = nullptr;
    }
}

Buffer CreateBuffer(WGPUDevice device, WGPUBufferUsage usage,
    const void *data, uint64_t size, const char *label)
{
    WGPUBufferDescriptor descriptor {};
    descriptor.nextInChain = nullptr;
    descriptor.label = StringViewToWGPUStringView(label);
    descriptor.usage = usage;
    descriptor.size = size;
    descriptor.mappedAtCreation = false;

    auto handle = wgpuDeviceCreateBuffer(device, &descriptor);
    Buffer result { handle };

    if (result.GetHandle() && data && size > 0)
        wgpuQueueWriteBuffer(wgpuDeviceGetQueue(device), result.GetHandle(), 0, data, size);

    return result;
}

Buffer CreateVertexBuffer(WGPUDevice device, const void *data,
    uint64_t size, const char *label)
{
    return CreateBuffer(device,
        WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst,
        data, size, label);
}

Buffer CreateIndexBuffer(WGPUDevice device, const void *data,
    uint64_t size, const char *label)
{
    return CreateBuffer(device,
        WGPUBufferUsage_Index | WGPUBufferUsage_CopyDst,
        data, size, label);
}

Buffer CreateUniformBuffer(WGPUDevice device, uint64_t size,
    const char *label)
{
    WGPUBufferDescriptor descriptor {};
    descriptor.nextInChain = nullptr;
    descriptor.label = StringViewToWGPUStringView(label);
    descriptor.usage = WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst;
    descriptor.size = size;
    descriptor.mappedAtCreation = false;

    auto handle = wgpuDeviceCreateBuffer(device, &descriptor);
    Buffer result { handle };

    return result;
}

}
