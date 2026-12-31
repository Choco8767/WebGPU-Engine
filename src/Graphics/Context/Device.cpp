#include "Device.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

#include "Graphics/Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

Device::Device(WGPUAdapter adapter, WGPUInstance instance)
{
    struct Context {
        WGPUDevice m_handle { nullptr };
        bool done { false };
    };

    Context context {};

    auto OnDeviceLost = [](
                            WGPUDevice const *,
                            WGPUDeviceLostReason reason,
                            WGPUStringView message,
                            void *,
                            void *) {
        std::cerr << "Device Lost (Reason=" << static_cast<int>(reason) << "): "
                  << (message.data ? std::string(message.data, message.length) : "")
                  << "\n";
    };

    auto OnUncapturedError = [](
                                 WGPUDevice const *,
                                 WGPUErrorType type,
                                 WGPUStringView message,
                                 void *,
                                 void *) {
        std::cerr << "Device Uncaptured Error (Type=" << static_cast<int>(type) << "): "
                  << (message.data ? std::string(message.data, message.length) : "")
                  << "\n";
    };

    WGPUDeviceLostCallbackInfo deviceLostCallbackInfo {};
    deviceLostCallbackInfo.mode = WGPUCallbackMode_AllowSpontaneous;
    deviceLostCallbackInfo.callback = OnDeviceLost;

    WGPUUncapturedErrorCallbackInfo uncapturedErrorCallbackInfo {};
    uncapturedErrorCallbackInfo.callback = OnUncapturedError;

    WGPUDeviceDescriptor descriptor {};
    descriptor.label = StringViewToWGPUStringView("Main Device");
    descriptor.deviceLostCallbackInfo = deviceLostCallbackInfo;
    descriptor.uncapturedErrorCallbackInfo = uncapturedErrorCallbackInfo;

    auto OnDevice = [](
                        WGPURequestDeviceStatus status,
                        WGPUDevice m_handle,
                        WGPUStringView,
                        void *userdata1,
                        void *) {
        auto *context = static_cast<Context *>(userdata1);

        if (status == WGPURequestDeviceStatus_Success)
            context->m_handle = m_handle;

        context->done = true;
    };

    WGPURequestDeviceCallbackInfo callbackInfo {};
    callbackInfo.mode = WGPUCallbackMode_AllowSpontaneous;
    callbackInfo.callback = OnDevice;
    callbackInfo.userdata1 = &context;

    wgpuAdapterRequestDevice(adapter, &descriptor, callbackInfo);

    while (!context.done)
        wgpuInstanceProcessEvents(instance);

    m_handle = context.m_handle;

    if (!m_handle) {
        throw std::runtime_error("'wgpuAdapterRequestDevice' Failed.");
    }
}

Device::~Device()
{
    Destroy();
}

Device::Device(Device &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

Device &Device::operator=(Device &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void Device::Destroy()
{
    if (m_handle) {
        wgpuDeviceRelease(m_handle);
        m_handle = nullptr;
    }
}

}
