#pragma once

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

struct Surface;

class Swapchain {
public:
    Swapchain() = default;
    explicit Swapchain(WGPUTextureFormat format);
    ~Swapchain();

    Swapchain(const Swapchain &) = delete;
    Swapchain &operator=(const Swapchain &) = delete;

    Swapchain(Swapchain &&other) noexcept;
    Swapchain &operator=(Swapchain &&other) noexcept;

    void DestroyView();

    bool Acquire(Surface &surface);
    void Present(Surface &surface);

    // Getters
    WGPUTextureView GetView() { return m_view; }
    WGPUTextureFormat GetFormat() { return m_format; }

private:
    WGPUTextureView m_view { nullptr };
    WGPUTextureFormat m_format {};
};

}
