#include "CommandBuffer.hpp"

namespace Engine::Graphics {

CommandBuffer::CommandBuffer(WGPUCommandBuffer m_handle)
    : m_handle(m_handle)
{
}

CommandBuffer::~CommandBuffer()
{
    Destroy();
}

CommandBuffer::CommandBuffer(CommandBuffer &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

CommandBuffer &CommandBuffer::operator=(CommandBuffer &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void CommandBuffer::Destroy()
{
    if (m_handle) {
        wgpuCommandBufferRelease(m_handle);
        m_handle = nullptr;
    }
}

void CommandBuffer::Submit(WGPUQueue queue)
{
    if (m_handle)
        wgpuQueueSubmit(queue, 1, &m_handle);
}

}
