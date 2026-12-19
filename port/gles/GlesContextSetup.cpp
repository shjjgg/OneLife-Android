#include "GlesContextSetup.h"

#ifdef __ANDROID__

// This translation unit talks to SDL2 / gl4es directly; it must not pull in
// the SDL1.2 compatibility headers.
#include <SDL.h>
#include <gl4esinit.h>

void onelineSetupGles1Context(void) {
    // gl4es runs an ES2 backend behind its desktop GL translation, so request
    // an OpenGL ES 2.0 EGL context from SDL2.
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                        SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    // Init constructors are disabled in the gl4es CMake configuration, so the
    // translator must be initialized explicitly before any GL call.
    initialize_gl4es();
}

#endif /* __ANDROID__ */
