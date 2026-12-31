#include "Instance.hpp"

#include <array>
#include <stdexcept>
#include <string_view>

#include <dawn/native/DawnNative.h>

namespace Engine::Graphics {

Instance::Instance()
{
    std::array<std::string_view, 1> searchPaths = { "." };

    dawn::native::DawnInstanceDescriptor dawnDescriptor;
    dawnDescriptor.additionalRuntimeSearchPaths = searchPaths;

    WGPUInstanceDescriptor instanceDescriptor {};
    instanceDescriptor.nextInChain = reinterpret_cast<WGPUChainedStruct *>(&dawnDescriptor);

    m_handle = wgpuCreateInstance(&instanceDescriptor);

    if (!m_handle)
        throw std::runtime_error("'wgpuCreateInstance' Failed.");
}
Instance::~Instance()
{
    Destroy();
}

Instance::Instance(Instance &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

Instance &Instance::operator=(Instance &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void Instance::Destroy()
{
    if (m_handle) {
        wgpuInstanceRelease(m_handle);
        m_handle = nullptr;
    }
}

}
