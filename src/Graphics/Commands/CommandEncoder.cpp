#include "CommandEncoder.hpp"

#include "CommandBuffer.hpp"

#include "../Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

CommandEncoder::CommandEncoder(WGPUDevice device, const char *label)
{
    WGPUCommandEncoderDescriptor descriptor {};
    if (label)
        descriptor.label = StringViewToWGPUStringView(label);

    m_handle = wgpuDeviceCreateCommandEncoder(device, &descriptor);
}

CommandEncoder::~CommandEncoder()
{
    Destroy();
}

CommandBuffer CommandEncoder::Finish(const char *label)
{
    if (!m_handle)
        return CommandBuffer {};

    WGPUCommandBufferDescriptor descriptor {};
    if (label)
        descriptor.label = StringViewToWGPUStringView(label);

    return CommandBuffer(wgpuCommandEncoderFinish(m_handle, &descriptor));
}

CommandEncoder::CommandEncoder(CommandEncoder &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

CommandEncoder &CommandEncoder::operator=(CommandEncoder &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void CommandEncoder::Destroy()
{
    if (m_handle) {
        wgpuCommandEncoderRelease(m_handle);
        m_handle = nullptr;
    }
}

}
