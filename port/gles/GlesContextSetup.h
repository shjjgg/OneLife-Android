/*
 * GlesContextSetup.h — request a GLES1.1 EGL context on Android.
 *
 * The game's fixed-function OpenGL code (glBegin/glEnd, immediate mode) only
 * runs on an OpenGL ES 1.x context. SDL2's default Android context is ES2,
 * so before the window is created we explicitly pin the context profile and
 * version through the SDL2 API (the SDL1.2 compatibility layer does not expose
 * context-version attributes).
 */
#ifndef ONELIFE_GLES_CONTEXT_SETUP_H
#define ONELIFE_GLES_CONTEXT_SETUP_H

#ifdef __ANDROID__
#ifdef __cplusplus
extern "C" {
#endif

/* Must be called after SDL_Init() and before the first GL window/surface. */
void onelineSetupGles1Context(void);

#ifdef __cplusplus
}
#endif
#endif /* __ANDROID__ */
#endif /* ONELIFE_GLES_CONTEXT_SETUP_H */
