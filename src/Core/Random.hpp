#pragma once
#include <glm/glm.hpp>
#include <random>

inline std::mt19937 &randomGenerator() {
    static std::mt19937 generator{ std::random_device{}() };
    return generator;
}

inline glm::vec3 randomVec3(float lo, float hi) {
    std::uniform_real_distribution<float> distribution(lo, hi);
    return { distribution(randomGenerator()), distribution(randomGenerator()), distribution(randomGenerator()) };
}
