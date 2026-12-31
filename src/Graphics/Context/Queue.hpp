#pragma once

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

class Queue {
public:
    Queue() = default;
    explicit Queue(WGPUDevice device);
    ~Queue();

    Queue(const Queue &) = delete;
    Queue &operator=(const Queue &) = delete;

    Queue(Queue &&other) noexcept;
    Queue &operator=(Queue &&other) noexcept;

    void Destroy();

    // Getters
    WGPUQueue GetHandle() { return m_handle; }

private:
    WGPUQueue m_handle { nullptr };
};

}
