#include "Texture.hpp"

#include "Graphics/Helpers/WGPUHelpers.hpp"

namespace Engine::Graphics {

Texture::Texture(WGPUDevice device, const TextureDescriptor &descriptor)
{
    WGPUTextureDescriptor textureDescriptor {};
    textureDescriptor.label = StringViewToWGPUStringView(descriptor.label);
    textureDescriptor.usage = descriptor.usage;
    textureDescriptor.dimension = WGPUTextureDimension_2D;
    textureDescriptor.size = { descriptor.width, descriptor.height, 1 };
    textureDescriptor.format = descriptor.format;
    textureDescriptor.mipLevelCount = 1;
    textureDescriptor.sampleCount = 1;

    m_handle = wgpuDeviceCreateTexture(device, &textureDescriptor);
    if (!m_handle)
        return;

    WGPUTextureViewDescriptor m_viewDescriptor {};
    m_viewDescriptor.label = StringViewToWGPUStringView(descriptor.label);
    m_viewDescriptor.format = descriptor.format;
    m_viewDescriptor.dimension = WGPUTextureViewDimension_2D;
    m_viewDescriptor.baseMipLevel = 0;
    m_viewDescriptor.mipLevelCount = 1;
    m_viewDescriptor.baseArrayLayer = 0;
    m_viewDescriptor.arrayLayerCount = 1;
    m_viewDescriptor.aspect = descriptor.aspect;

    m_view = wgpuTextureCreateView(m_handle, &m_viewDescriptor);
}

Texture::~Texture()
{
    Destroy();
}

Texture::Texture(Texture &&other) noexcept
    : m_handle(other.m_handle)
    , m_view(other.m_view)
{
    other.m_handle = nullptr;
    other.m_view = nullptr;
}

Texture &Texture::operator=(Texture &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        m_view = other.m_view;
        other.m_handle = nullptr;
        other.m_view = nullptr;
    }
    return *this;
}

void Texture::Destroy()
{
    if (m_view) {
        wgpuTextureViewRelease(m_view);
        m_view = nullptr;
    }
    if (m_handle) {
        wgpuTextureRelease(m_handle);
        m_handle = nullptr;
    }
}

}
