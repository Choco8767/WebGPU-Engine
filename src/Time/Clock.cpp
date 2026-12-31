#include "Clock.hpp"

#include <SDL3/SDL.h>

namespace Engine::Time {

Clock::Clock()
    : m_previous(SDL_GetPerformanceCounter())
    , m_frequency(SDL_GetPerformanceFrequency())
{
}

float Clock::Tick()
{
    uint64_t now = SDL_GetPerformanceCounter();

    m_deltaTime = static_cast<float>(static_cast<double>(now - m_previous) / static_cast<double>(m_frequency));
    m_previous = now;

    if (m_deltaTime > 0.1f)
        m_deltaTime = 1 / 60.0f;

    return m_deltaTime;
}

float Clock::GetDeltaTime() const
{
    return m_deltaTime;
}

}
