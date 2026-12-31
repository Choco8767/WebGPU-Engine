#pragma once

#include <cstdint>
#include <vector>

#include <glm/glm.hpp>

namespace Engine::Assets {

struct Mesh {
    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec4> colors;
    std::vector<glm::vec2> texCoords;

    std::vector<uint16_t> indices;
};

}
