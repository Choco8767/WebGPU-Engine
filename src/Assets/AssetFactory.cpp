#include "AssetFactory.hpp"

#include <cstring>

#include "Graphics/Context/Device.hpp"
#include "Graphics/Resources/Buffer.hpp"

namespace Engine::Assets {

static constexpr uint64_t kVertexStride = 48;

static void InterleaveVertex(uint8_t *destination, glm::vec3 position, glm::vec3 normal,
    glm::vec4 color, glm::vec2 texCoord)
{
    std::memcpy(destination, &position, sizeof(glm::vec3));
    std::memcpy(destination + 12, &normal, sizeof(glm::vec3));
    std::memcpy(destination + 24, &color, sizeof(glm::vec4));
    std::memcpy(destination + 40, &texCoord, sizeof(glm::vec2));
}

MeshComponent AssetFactory::CreateMeshComponent(Graphics::Device &device, Mesh const &mesh)
{
    MeshComponent component {};

    uint64_t vertexCount = mesh.positions.size();
    uint64_t vertexDataSize = vertexCount * kVertexStride;
    std::vector<uint8_t> interleaved(vertexDataSize);

    for (uint64_t i = 0; i < vertexCount; ++i) {
        InterleaveVertex(
            interleaved.data() + i * kVertexStride,
            mesh.positions[i],
            mesh.normals[i],
            mesh.colors[i],
            mesh.texCoords[i]);
    }

    component.vertices = Graphics::CreateVertexBuffer(
        device.GetHandle(), interleaved.data(), interleaved.size(), "MeshVertexBuffer");
    component.vertexBufferSize = interleaved.size();

    component.indices = Graphics::CreateIndexBuffer(
        device.GetHandle(), mesh.indices.data(),
        mesh.indices.size() * sizeof(uint16_t),
        "MeshIndexBuffer");
    component.indexBufferSize = mesh.indices.size() * sizeof(uint16_t);

    component.indexCount = static_cast<uint32_t>(mesh.indices.size());

    return component;
}

}
