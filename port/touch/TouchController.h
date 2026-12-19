/*
 * TouchController.h — touch -> mouse adaptation for the Android port.
 *
 * The game is fully mouse-driven: pointer down/drag/up and left/right
 * buttons. SDL2 already synthesizes a left-button mouse event from the
 * first finger. This controller adds the missing touch gestures:
 *
 *   - Second finger contact  -> right mouse button (down / up)
 *   - Long press (first finger held still past the threshold) -> right click
 *
 * The controller runs as an SDL event watcher and pushes synthetic mouse
 * button events into the SDL queue; the existing SDL1.2 event pipeline and
 * all game/UI code stay untouched.
 */
#ifndef ONELIFE_TOUCH_CONTROLLER_H
#define ONELIFE_TOUCH_CONTROLLER_H

#ifdef __ANDROID__

#ifdef __cplusplus
extern "C" {
#endif

/* Install the touch watcher / long-press timer. Called once after SDL_Init. */
void onelineTouchInit(void);

/* Remove the watcher and stop timers. Called on shutdown. */
void onelineTouchShutdown(void);

#ifdef __cplusplus
}
#endif

#endif /* __ANDROID__ */
#endif /* ONELIFE_TOUCH_CONTROLLER_H */
