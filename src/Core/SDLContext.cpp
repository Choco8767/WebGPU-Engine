#include "SDLContext.hpp"

#include <format>
#include <stdexcept>

#include <SDL3/SDL.h>

namespace {
int s_activeContexts = 0;
}

SDLContext::SDLContext()
{
    if (s_activeContexts > 0) {
        ++s_activeContexts;
        return;
    }

    const SDL_InitFlags flags = SDL_INIT_VIDEO | SDL_INIT_EVENTS;
    if (!SDL_Init(flags)) {
        throw std::runtime_error(
            std::format("Failed to Initialize SDL Systems: {}", SDL_GetError()));
    }

    s_activeContexts = 1;
}

SDLContext::~SDLContext()
{
    if (s_activeContexts <= 0) {
        return;
    }

    --s_activeContexts;
    if (s_activeContexts == 0) {
        SDL_Quit();
    }
}
