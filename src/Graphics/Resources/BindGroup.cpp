#include "BindGroup.hpp"

#include "Graphics/Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

BindGroup::BindGroup(WGPUDevice device, WGPUBindGroupLayout layout,
    WGPUBuffer buffer, uint64_t size)
{
    WGPUBindGroupEntry entry {};
    entry.binding = 0;
    entry.buffer = buffer;
    entry.size = size;

    WGPUBindGroupDescriptor descriptor {};
    descriptor.label = StringViewToWGPUStringView("Uniform BindGroup");
    descriptor.layout = layout;
    descriptor.entryCount = 1;
    descriptor.entries = &entry;

    m_handle = wgpuDeviceCreateBindGroup(device, &descriptor);
}

BindGroup::~BindGroup()
{
    Destroy();
}

BindGroup::BindGroup(BindGroup &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

BindGroup &BindGroup::operator=(BindGroup &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void BindGroup::Destroy()
{
    if (m_handle) {
        wgpuBindGroupRelease(m_handle);
        m_handle = nullptr;
    }
}

}
