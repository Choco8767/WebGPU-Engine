#pragma once

#include <cstdint>

namespace Engine::Time {

class Clock {
public:
    Clock();

    float Tick();
    float GetDeltaTime() const;

private:
    uint64_t m_previous;
    uint64_t m_frequency;

    float m_deltaTime = 0.0f;
};

}
