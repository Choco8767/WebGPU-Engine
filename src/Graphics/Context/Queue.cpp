#include "Queue.hpp"

#include <stdexcept>

namespace Engine::Graphics {

Queue::Queue(WGPUDevice device)
{
    m_handle = wgpuDeviceGetQueue(device);

    if (!m_handle) {
        throw std::runtime_error("'wgpuDeviceGetQueue' Failed.");
    }
}

Queue::~Queue()
{
    Destroy();
}

Queue::Queue(Queue &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

Queue &Queue::operator=(Queue &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void Queue::Destroy()
{
    if (m_handle) {
        wgpuQueueRelease(m_handle);
        m_handle = nullptr;
    }
}

}
