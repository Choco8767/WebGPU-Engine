#pragma once

#include <webgpu/webgpu.h>

#include "Assets/Mesh.hpp"

#include "ECS/Components/MeshComponent.hpp"

namespace Engine::Graphics {
struct Device;
}

namespace Engine::Assets {

class AssetFactory {
public:
    static MeshComponent CreateMeshComponent(Graphics::Device &device, Mesh const &mesh);
};

}
