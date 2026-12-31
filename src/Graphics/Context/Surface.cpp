#include "Surface.hpp"

#include <stdexcept>

#include <SDL3/SDL.h>
#if defined(SDL_PLATFORM_MACOS)
#include <SDL3/SDL_metal.h>
#endif

#include "Graphics/Helpers/WGPUHelpers.hpp"

#include "Window/Window.hpp"

namespace Engine::Graphics {

Surface::Surface(Window::Window &window, WGPUInstance instance)
{
    SDL_PropertiesID props = SDL_GetWindowProperties(window.GetHandle());
    if (!props)
        throw std::runtime_error(std::string("'SDL_GetWindowProperties' Failed: ") + SDL_GetError());

#if defined(SDL_PLATFORM_WINDOWS)
    WGPUSurfaceSourceWindowsHWND hwndDescriptor {};
    hwndDescriptor.chain.sType = WGPUSType_SurfaceSourceWindowsHWND;
    hwndDescriptor.hinstance = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_INSTANCE_POINTER, nullptr);
    hwndDescriptor.hwnd = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);

    WGPUSurfaceDescriptor surfaceDescriptor {};
    surfaceDescriptor.nextInChain = reinterpret_cast<WGPUChainedStruct *>(&hwndDescriptor);
    surfaceDescriptor.label = StringViewToWGPUStringView("Main Surface");

    m_handle = wgpuInstanceCreateSurface(instance, &surfaceDescriptor);

#elif defined(SDL_PLATFORM_MACOS)
    WGPUSurfaceSourceMetalLayer metalDescriptor {};
    metalDescriptor.chain.sType = WGPUSType_SurfaceSourceMetalLayer;
    metalDescriptor.layer = SDL_Metal_GetLayer(metalView);

    WGPUSurfaceDescriptor surfaceDescriptor {};
    surfaceDescriptor.nextInChain = reinterpret_cast<WGPUChainedStruct *>(&metalDescriptor);
    surfaceDescriptor.label = StringViewToWGPUStringView("Main Surface");

    m_handle = wgpuInstanceCreateSurface(instance, &surfaceDescriptor);

#elif defined(SDL_PLATFORM_LINUX)
    // SDL3 defaults to Wayland when available; check which video driver is active at runtime
    const char *driver = SDL_GetCurrentVideoDriver();
    if (driver && SDL_strcmp(driver, "x11") == 0) {
        WGPUSurfaceSourceXlibWindow xlibDescriptor {};
        xlibDescriptor.chain.sType = WGPUSType_SurfaceSourceXlibWindow;
        xlibDescriptor.display = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_X11_DISPLAY_POINTER, nullptr);
        xlibDescriptor.window = static_cast<uint64_t>(
            SDL_GetNumberProperty(props, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0));

        WGPUSurfaceDescriptor surfaceDescriptor {};
        surfaceDescriptor.nextInChain = reinterpret_cast<WGPUChainedStruct *>(&xlibDescriptor);
        surfaceDescriptor.label = StringViewToWGPUStringView("Main Surface");

        m_handle = wgpuInstanceCreateSurface(instance, &surfaceDescriptor);
    } else if (driver && SDL_strcmp(driver, "wayland") == 0) {
        WGPUSurfaceSourceWaylandSurface waylandDescriptor {};
        waylandDescriptor.chain.sType = WGPUSType_SurfaceSourceWaylandSurface;
        waylandDescriptor.display = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, nullptr);
        waylandDescriptor.surface = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, nullptr);

        WGPUSurfaceDescriptor surfaceDescriptor {};
        surfaceDescriptor.nextInChain = reinterpret_cast<WGPUChainedStruct *>(&waylandDescriptor);
        surfaceDescriptor.label = StringViewToWGPUStringView("Main Surface");

        m_handle = wgpuInstanceCreateSurface(instance, &surfaceDescriptor);
    } else {
        throw std::runtime_error("Unsupported Linux SDL Video Driver for WebGPU.");
    }

#else
#error "Unsupported SDL Platform for WebGPU."
#endif

    if (!m_handle)
        throw std::runtime_error("'wgpuInstanceCreateSurface' Failed.");
}

Surface::~Surface()
{
    Destroy();
}

Surface::Surface(Surface &&other) noexcept
    : m_handle(other.m_handle)
{
    other.m_handle = nullptr;
}

Surface &Surface::operator=(Surface &&other) noexcept
{
    if (this != &other) {
        Destroy();
        m_handle = other.m_handle;
        other.m_handle = nullptr;
    }
    return *this;
}

void Surface::Destroy()
{
    if (m_handle) {
        wgpuSurfaceUnconfigure(m_handle);
        wgpuSurfaceRelease(m_handle);
        m_handle = nullptr;
    }
}

void Surface::Configure(WGPUDevice device, int width, int height)
{
    WGPUSurfaceConfiguration configuration {};
    configuration.device = device;
    configuration.format = WGPUTextureFormat_BGRA8Unorm;
    configuration.usage = WGPUTextureUsage_RenderAttachment;
    configuration.width = static_cast<uint32_t>(width);
    configuration.height = static_cast<uint32_t>(height);
    configuration.presentMode = WGPUPresentMode_Fifo;
    configuration.alphaMode = WGPUCompositeAlphaMode_Auto;

    wgpuSurfaceConfigure(m_handle, &configuration);
}

}
