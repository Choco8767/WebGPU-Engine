#include "Adapter.hpp"

#include <format>
#include <stdexcept>

#include "Graphics/Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

namespace {

#if defined(_WIN32)
    constexpr WGPUBackendType PREFERRED_BACKEND = WGPUBackendType_D3D12;
#elif defined(__APPLE__)
    constexpr WGPUBackendType PREFERRED_BACKEND = WGPUBackendType_Metal;
#else
    constexpr WGPUBackendType PREFERRED_BACKEND = WGPUBackendType_Vulkan;
#endif

    struct AdapterRequestResult {
        WGPUAdapter m_handle { nullptr };
        WGPURequestAdapterStatus status { WGPURequestAdapterStatus_Error };
        std::string message;
        bool done { false };
    };

    WGPUAdapter RequestAdapterOnce(
        WGPUInstance instance,
        WGPUBackendType backendType,
        WGPUPowerPreference powerPreference,
        WGPURequestAdapterStatus &outStatus,
        std::string &outMessage)
    {
        AdapterRequestResult result {};

        WGPURequestAdapterOptions options {};
        options.backendType = backendType;
        options.powerPreference = powerPreference;

        auto onAdapter = [](
                             WGPURequestAdapterStatus status,
                             WGPUAdapter adapterm_Handle,
                             WGPUStringView message,
                             void *userdata1,
                             void *) {
            auto *ctx = static_cast<AdapterRequestResult *>(userdata1);
            ctx->status = status;
            ctx->message = WGPUStringViewToStringView(message);
            if (status == WGPURequestAdapterStatus_Success) {
                ctx->m_handle = adapterm_Handle;
            }
            ctx->done = true;
        };

        WGPURequestAdapterCallbackInfo callbackInfo {};
        callbackInfo.mode = WGPUCallbackMode_AllowSpontaneous;
        callbackInfo.callback = onAdapter;
        callbackInfo.userdata1 = &result;

        wgpuInstanceRequestAdapter(instance, &options, callbackInfo);

        while (!result.done) {
            wgpuInstanceProcessEvents(instance);
        }

        outStatus = result.status;
        outMessage = std::move(result.message);
        return result.m_handle;
    }

}

Adapter::Adapter(WGPUInstance instance)
{
    if (!instance) {
        throw std::invalid_argument("Adapter Requires a Valid WGPUInstance.");
    }

    WGPURequestAdapterStatus status {};
    std::string primaryMessage;
    m_handle = RequestAdapterOnce(
        instance,
        PREFERRED_BACKEND,
        WGPUPowerPreference_HighPerformance,
        status,
        primaryMessage);

    if (!m_handle && PREFERRED_BACKEND != WGPUBackendType_Undefined) {
        std::string fallbackMessage;
        m_handle = RequestAdapterOnce(
            instance,
            WGPUBackendType_Undefined,
            WGPUPowerPreference_HighPerformance,
            status,
            fallbackMessage);

        if (!m_handle) {
            throw std::runtime_error(std::format(
                "wgpuInstanceRequestAdapter Failed.\nPreferred Backend Status: {},\nMessage: '{}',\nFallback Status: {},\nMessage: '{}'.",
                static_cast<int>(status),
                primaryMessage,
                static_cast<int>(status),
                fallbackMessage));
        }

        return;
    }

    if (!m_handle) {
        throw std::runtime_error(std::format(
            "wgpuInstanceRequestAdapter Failed.\nStatus: {},\nMessage: '{}'.",
            static_cast<int>(status),
            primaryMessage));
    }
}

Adapter::~Adapter()
{
    Destroy();
}

Adapter::Adapter(Adapter &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

Adapter &Adapter::operator=(Adapter &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void Adapter::Destroy()
{
    if (m_handle) {
        wgpuAdapterRelease(m_handle);
        m_handle = nullptr;
    }
}

}
