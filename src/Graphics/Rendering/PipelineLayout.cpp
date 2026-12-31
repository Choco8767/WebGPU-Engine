#include "PipelineLayout.hpp"

#include "Graphics/Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

PipelineLayout::PipelineLayout(WGPUDevice device, WGPUBindGroupLayout bindGroupLayout)
{
    WGPUPipelineLayoutDescriptor descriptor {};
    descriptor.label = StringViewToWGPUStringView("PipelineLayout");
    descriptor.bindGroupLayoutCount = 1;
    descriptor.bindGroupLayouts = &bindGroupLayout;

    m_handle = wgpuDeviceCreatePipelineLayout(device, &descriptor);
}

PipelineLayout::~PipelineLayout()
{
    Destroy();
}

PipelineLayout::PipelineLayout(PipelineLayout &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

PipelineLayout &PipelineLayout::operator=(PipelineLayout &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void PipelineLayout::Destroy()
{
    if (m_handle) {
        wgpuPipelineLayoutRelease(m_handle);
        m_handle = nullptr;
    }
}

}
