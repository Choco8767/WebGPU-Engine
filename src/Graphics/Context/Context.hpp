#pragma once

#include "Adapter.hpp"
#include "Device.hpp"
#include "Instance.hpp"
#include "Queue.hpp"
#include "Surface.hpp"

#include <webgpu/webgpu.h>

namespace Engine::Window {
struct Window;
}

namespace Engine::Graphics {

class Context {
public:
    Context(Window::Window &window);
    ~Context();

    Context(const Context &) = delete;
    Context &operator=(const Context &) = delete;

    Context(Context &&other) noexcept = default;
    Context &operator=(Context &&other) noexcept = default;

    void ConfigureSurface(int width, int height);

    // Getters
    Instance &GetInstance() { return m_instance; }
    const Instance &GetInstance() const { return m_instance; }
    Adapter &GetAdapter() { return m_adapter; }
    const Adapter &GetAdapter() const { return m_adapter; }
    Device &GetDevice() { return m_device; }
    const Device &GetDevice() const { return m_device; }
    Queue &GetQueue() { return m_queue; }
    const Queue &GetQueue() const { return m_queue; }
    Surface &GetSurface() { return m_surface; }
    const Surface &GetSurface() const { return m_surface; }

private:
    Instance m_instance;
    Adapter m_adapter;
    Device m_device;
    Queue m_queue;
    Surface m_surface;
};

}
