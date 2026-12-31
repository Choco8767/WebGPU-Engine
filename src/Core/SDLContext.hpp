#pragma once

class SDLContext {
public:
    SDLContext();
    ~SDLContext();

    SDLContext(const SDLContext &) = delete;
    SDLContext &operator=(const SDLContext &) = delete;
    SDLContext(SDLContext &&) = delete;
    SDLContext &operator=(SDLContext &&) = delete;
};
