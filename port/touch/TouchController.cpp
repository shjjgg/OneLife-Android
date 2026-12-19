#include "TouchController.h"

#ifdef __ANDROID__

#include <SDL.h>
#include <SDL_touch.h>
#include <stdlib.h>
#include <string.h>

/* Long-press -> right click, in milliseconds. */
#define LONG_PRESS_MS       400
/* Movement slop before a press is considered a drag (cancels long press). */
#define MOVE_SLOP_PX        12

static SDL_Window  *tc_window        = NULL;
static SDL_EventFilter tc_watcher    = NULL;
static SDL_TimerID  tc_longpress_timer = 0;

static int          tc_first_down    = 0;
static SDL_FingerID tc_first_id       = 0;
static int          tc_first_x       = 0;
static int          tc_first_y       = 0;
static int          tc_moved         = 0;
static int          tc_longpress_fired = 0;

static int          tc_second_down   = 0;
static SDL_FingerID tc_second_id      = 0;
static int          tc_second_x       = 0;
static int          tc_second_y       = 0;

static void tc_window_size(int *w, int *h) {
    if (tc_window == NULL) {
        tc_window = SDL_GetMouseFocus();
    }
    if (tc_window != NULL) {
        SDL_GetWindowSize(tc_window, w, h);
    } else {
        *w = 0;
        *h = 0;
    }
}

static void tc_push_right_button(int pressed, int x, int y) {
    SDL_Event e;
    memset(&e, 0, sizeof(e));
    e.type = pressed ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
    e.button.button = SDL_BUTTON_RIGHT;
    e.button.state  = pressed ? SDL_PRESSED : SDL_RELEASED;
    e.button.x = x;
    e.button.y = y;
    e.button.which = SDL_TOUCH_MOUSEID;
    SDL_PushEvent(&e);
}

static Uint32 tc_longpress_cb(Uint32 /*interval*/, void * /*param*/) {
    tc_longpress_timer = 0;
    if (tc_first_down && !tc_moved && !tc_longpress_fired) {
        tc_longpress_fired = 1;
        tc_push_right_button(1, tc_first_x, tc_first_y);
        tc_push_right_button(0, tc_first_x, tc_first_y);
    }
    return 0;
}

static int tc_event_watcher(void * /*userdata*/, SDL_Event *e) {
    int w, h;
    tc_window_size(&w, &h);
    if (w == 0 || h == 0) {
        return 0;
    }

    switch (e->type) {
    case SDL_FINGERDOWN: {
        int x = (int)(e->tfinger.x * w);
        int y = (int)(e->tfinger.y * h);
        if (!tc_first_down) {
            tc_first_down    = 1;
            tc_first_id      = e->tfinger.fingerId;
            tc_first_x       = x;
            tc_first_y       = y;
            tc_moved         = 0;
            tc_longpress_fired = 0;
            if (tc_longpress_timer == 0) {
                tc_longpress_timer = SDL_AddTimer(LONG_PRESS_MS,
                                                 tc_longpress_cb, NULL);
            }
        } else if (!tc_second_down) {
            tc_second_down = 1;
            tc_second_id   = e->tfinger.fingerId;
            tc_second_x    = x;
            tc_second_y    = y;
            // Second finger acts as the right mouse button.
            tc_push_right_button(1, x, y);
        }
        break;
    }

    case SDL_FINGERMOTION: {
        if (tc_first_down && e->tfinger.fingerId == tc_first_id) {
            int x = (int)(e->tfinger.x * w);
            int y = (int)(e->tfinger.y * h);
            if (abs(x - tc_first_x) > MOVE_SLOP_PX ||
                abs(y - tc_first_y) > MOVE_SLOP_PX) {
                tc_moved = 1;
                if (tc_longpress_timer != 0) {
                    SDL_RemoveTimer(tc_longpress_timer);
                    tc_longpress_timer = 0;
                }
            }
        }
        break;
    }

    case SDL_FINGERUP: {
        if (tc_second_down && e->tfinger.fingerId == tc_second_id) {
            tc_push_right_button(0, tc_second_x, tc_second_y);
            tc_second_down = 0;
        } else if (tc_first_down && e->tfinger.fingerId == tc_first_id) {
            if (tc_longpress_timer != 0) {
                SDL_RemoveTimer(tc_longpress_timer);
                tc_longpress_timer = 0;
            }
            tc_first_down = 0;
            tc_moved = 0;
            tc_longpress_fired = 0;
        }
        break;
    }

    default:
        break;
    }
    return 0;
}

void onelineTouchInit(void) {
    tc_watcher = tc_event_watcher;
    SDL_AddEventWatch(tc_watcher, NULL);
}

void onelineTouchShutdown(void) {
    if (tc_longpress_timer != 0) {
        SDL_RemoveTimer(tc_longpress_timer);
        tc_longpress_timer = 0;
    }
    if (tc_watcher != NULL) {
        SDL_DelEventWatch(tc_watcher, NULL);
        tc_watcher = NULL;
    }
}

#endif /* __ANDROID__ */
