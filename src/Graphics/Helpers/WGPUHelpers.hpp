#pragma once

#include <string_view>

#include <webgpu/webgpu.h>

[[nodiscard]] constexpr WGPUStringView StringViewToWGPUStringView(std::string_view string) noexcept {
    WGPUStringView view;
    view.data = string.data();
    view.length = string.size();

    return view;
}

[[nodiscard]] constexpr std::string_view WGPUStringViewToStringView(WGPUStringView view) noexcept {
    if (!view.data)
        return {};

    if (view.length == WGPU_STRLEN)
        return std::string_view(view.data);

    return std::string_view(view.data, view.length);
}
