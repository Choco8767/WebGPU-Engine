#pragma once

#include <cstdint>

#include <webgpu/webgpu.h>

namespace Engine::Graphics {

struct TextureDescriptor {
    const char *label = nullptr;
    WGPUTextureFormat format = WGPUTextureFormat_Undefined;
    WGPUTextureUsage usage = WGPUTextureUsage_None;
    uint32_t width = 0;
    uint32_t height = 0;
    WGPUTextureAspect aspect = WGPUTextureAspect_All;
};

class Texture {
public:
    Texture() = default;
    explicit Texture(WGPUDevice device, const TextureDescriptor &descriptor);
    ~Texture();

    Texture(const Texture &) = delete;
    Texture &operator=(const Texture &) = delete;

    Texture(Texture &&other) noexcept;
    Texture &operator=(Texture &&other) noexcept;

    void Destroy();

    // Getters
    WGPUTexture GetHandle() { return m_handle; }
    WGPUTextureView GetView() { return m_view; }

private:
    WGPUTexture m_handle { nullptr };
    WGPUTextureView m_view { nullptr };
};

}
