#pragma once

#include <webgpu/webgpu.h>

namespace Engine::Window {
struct Window;
}

namespace Engine::Graphics {

class Surface {
public:
    Surface(Window::Window &window, WGPUInstance instance);
    ~Surface();

    Surface(const Surface &) = delete;
    Surface &operator=(const Surface &) = delete;

    Surface(Surface &&other) noexcept;
    Surface &operator=(Surface &&other) noexcept;

    void Destroy();

    void Configure(WGPUDevice device, int width, int height);

    // Getters
    WGPUSurface GetHandle() { return m_handle; }

private:
    WGPUSurface m_handle { nullptr };
};

}
