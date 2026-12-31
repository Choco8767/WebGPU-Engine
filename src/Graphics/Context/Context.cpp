#include "Context.hpp"

#include "Window/Window.hpp"

namespace Engine::Graphics {

Context::Context(Window::Window &window)
    : m_instance()
    , m_adapter(m_instance.GetHandle())
    , m_device(m_adapter.GetHandle(), m_instance.GetHandle())
    , m_surface(window, m_instance.GetHandle())
    , m_queue(m_device.GetHandle())
{
}

Context::~Context() = default;

void Context::ConfigureSurface(int width, int height)
{
    m_surface.Configure(m_device.GetHandle(), width, height);
}

}
