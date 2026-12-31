#include "BindGroupLayout.hpp"

#include "Graphics/Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

BindGroupLayout::BindGroupLayout(WGPUDevice device)
{
    WGPUBindGroupLayoutEntry entry {};
    entry.binding = 0;
    entry.visibility = WGPUShaderStage_Vertex;
    entry.buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    entry.buffer.hasDynamicOffset = true;

    WGPUBindGroupLayoutDescriptor descriptor {};
    descriptor.label = StringViewToWGPUStringView("Uniform BindGroupLayout");
    descriptor.entryCount = 1;
    descriptor.entries = &entry;

    m_handle = wgpuDeviceCreateBindGroupLayout(device, &descriptor);
}

BindGroupLayout::~BindGroupLayout()
{
    Destroy();
}

BindGroupLayout::BindGroupLayout(BindGroupLayout &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

BindGroupLayout &BindGroupLayout::operator=(BindGroupLayout &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void BindGroupLayout::Destroy()
{
    if (m_handle) {
        wgpuBindGroupLayoutRelease(m_handle);
        m_handle = nullptr;
    }
}

}
