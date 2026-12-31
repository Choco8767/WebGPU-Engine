#include "Swapchain.hpp"

#include "../Context/Surface.hpp"
#include "../Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

Swapchain::Swapchain(WGPUTextureFormat format)
    : m_format(format)
{
}

Swapchain::~Swapchain()
{
    DestroyView();
}

Swapchain::Swapchain(Swapchain &&other) noexcept
    : m_view(other.m_view)
    , m_format(other.m_format)
{
    other.m_view = nullptr;
}

Swapchain &Swapchain::operator=(Swapchain &&other) noexcept
{
    if (this != &other) {
        DestroyView();
        m_view = other.m_view;
        m_format = other.m_format;
        other.m_view = nullptr;
    }
    return *this;
}

bool Swapchain::Acquire(Surface &surface)
{
    DestroyView();

    WGPUSurfaceTexture surfaceTexture {};
    wgpuSurfaceGetCurrentTexture(surface.GetHandle(), &surfaceTexture);
    if (!surfaceTexture.texture)
        return false;

    WGPUTextureViewDescriptor descriptor {};
    descriptor.label = StringViewToWGPUStringView("Swapchain TextureView");
    descriptor.format = m_format;
    descriptor.dimension = WGPUTextureViewDimension_2D;
    descriptor.baseMipLevel = 0;
    descriptor.mipLevelCount = 1;
    descriptor.baseArrayLayer = 0;
    descriptor.arrayLayerCount = 1;
    descriptor.aspect = WGPUTextureAspect_All;

    m_view = wgpuTextureCreateView(surfaceTexture.texture, &descriptor);
    return m_view != nullptr;
}

void Swapchain::Present(Surface &surface)
{
    wgpuSurfacePresent(surface.GetHandle());
    DestroyView();
}

void Swapchain::DestroyView()
{
    if (m_view) {
        wgpuTextureViewRelease(m_view);
        m_view = nullptr;
    }
}

}
