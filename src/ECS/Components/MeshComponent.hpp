#pragma once

#include <cstdint>

#include "Graphics/Resources/Buffer.hpp"

struct MeshComponent {
    Engine::Graphics::Buffer vertices {};
    uint64_t vertexBufferSize { 0 };

    Engine::Graphics::Buffer indices {};
    uint64_t indexBufferSize { 0 };

    uint32_t indexCount { 0 };
};
