#include "ShaderModule.hpp"

#include "Graphics/Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

ShaderModule::ShaderModule(WGPUDevice device, const char *label, const std::string &wgsl)
{
    WGPUShaderSourceWGSL wgslShaderSource {};
    wgslShaderSource.chain.sType = WGPUSType_ShaderSourceWGSL;
    wgslShaderSource.code = StringViewToWGPUStringView(wgsl);

    WGPUShaderModuleDescriptor descriptor {};
    descriptor.nextInChain = &wgslShaderSource.chain;
    descriptor.label = StringViewToWGPUStringView(label);

    m_handle = wgpuDeviceCreateShaderModule(device, &descriptor);
}

ShaderModule::~ShaderModule()
{
    Destroy();
}

ShaderModule::ShaderModule(ShaderModule &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

ShaderModule &ShaderModule::operator=(ShaderModule &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void ShaderModule::Destroy()
{
    if (m_handle) {
        wgpuShaderModuleRelease(m_handle);
        m_handle = nullptr;
    }
}

}
