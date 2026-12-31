#pragma once

#include "Resources/Buffer.hpp"
#include "Resources/ShaderModule.hpp"

namespace Engine::Graphics {

struct RendererResources {
    Buffer uniformBuffer {};

    ShaderModule vertexShaderModule {};
    ShaderModule fragmentShaderModule {};
};

}
