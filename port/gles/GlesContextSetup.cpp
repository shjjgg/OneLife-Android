#include "GlesContextSetup.h"

#ifdef __ANDROID__

// This translation unit talks to SDL2 directly; it must not pull in the
// SDL1.2 compatibility headers.
#include <SDL.h>

void onelineSetupGles1Context(void) {
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                        SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
}

#endif /* __ANDROID__ */
