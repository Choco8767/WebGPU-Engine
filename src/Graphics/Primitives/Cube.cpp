#include "Cube.hpp"

#include <glm/glm.hpp>

#include "Assets/Mesh.hpp"

namespace Engine::Graphics {

Assets::Mesh CreateCubeMesh()
{
    std::vector<glm::vec3> positions {
        { -0.5f, -0.5f,  0.5f },
        {  0.5f, -0.5f,  0.5f },
        {  0.5f,  0.5f,  0.5f },
        { -0.5f,  0.5f,  0.5f },
        { -0.5f, -0.5f, -0.5f },
        {  0.5f, -0.5f, -0.5f },
        {  0.5f,  0.5f, -0.5f },
        { -0.5f,  0.5f, -0.5f },
    };

    std::vector<glm::vec3> normals;
    normals.reserve(positions.size());
    for (auto const &position : positions)
        normals.push_back(glm::normalize(position));

    std::vector<glm::vec4> colors {
        { 1.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 1.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 1.0f, 1.0f },
        { 1.0f, 1.0f, 1.0f, 1.0f },
        { 0.0f, 1.0f, 1.0f, 1.0f },
        { 1.0f, 0.0f, 1.0f, 1.0f },
        { 1.0f, 1.0f, 0.0f, 1.0f },
        { 0.5f, 0.5f, 0.5f, 1.0f },
    };

    std::vector<glm::vec2> texCoords(8, glm::vec2 { 0.0f, 0.0f });

    std::vector<uint16_t> indices {
        0, 1, 2, 2, 3, 0,
        1, 5, 6, 6, 2, 1,
        7, 6, 5, 5, 4, 7,
        4, 0, 3, 3, 7, 4,
        3, 2, 6, 6, 7, 3,
        4, 5, 1, 1, 0, 4,
    };

    return Assets::Mesh {
        std::move(positions),
        std::move(normals),
        std::move(colors),
        std::move(texCoords),
        std::move(indices),
    };
}

}
