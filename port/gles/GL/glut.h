/*
 * GLUT stub header for the Android port.
 *
 * The desktop build drives a GLUT window; on Android the SDL2 frontend owns
 * the window and input. These are compile-only no-ops so the platform-neutral
 * ScreenGL class still compiles. No GLUT loop or callback is invoked.
 *
 * Callback setters are templates so they accept any upstream callback
 * signature without an implicit function-pointer conversion.
 */
#ifndef ONELIFE_OVERLAY_GL_GLUT_H
#define ONELIFE_OVERLAY_GL_GLUT_H

#ifdef __ANDROID__

#define GLUT_RGB        0x0000
#define GLUT_DOUBLE     0x0002
#define GLUT_DEPTH      0x0010
#define GLUT_FULLSCREEN 0x0008
#define GLUT_GAME_MODE_POSSIBLE 1
#define GLUT_DOWN       0
#define GLUT_UP         1

#define GLUT_KEY_F1     100
#define GLUT_KEY_F2     101
#define GLUT_KEY_F3     102
#define GLUT_KEY_F4     103
#define GLUT_KEY_F5     104
#define GLUT_KEY_F6     105
#define GLUT_KEY_F7     106
#define GLUT_KEY_F8     107
#define GLUT_KEY_F9     108
#define GLUT_KEY_F10    109
#define GLUT_KEY_F11    110
#define GLUT_KEY_F12    111
#define GLUT_KEY_LEFT   112
#define GLUT_KEY_UP     113
#define GLUT_KEY_RIGHT  114
#define GLUT_KEY_DOWN   115
#define GLUT_KEY_PAGE_UP   116
#define GLUT_KEY_PAGE_DOWN 117
#define GLUT_KEY_HOME   118
#define GLUT_KEY_END    119
#define GLUT_KEY_INSERT 120

static inline void glutInitDisplayMode(unsigned int) {}
static inline void glutInitWindowSize(int, int) {}
static inline int  glutCreateWindow(const char *) { return 0; }
static inline void glutGameModeString(const char *) {}
static inline int  glutGameModeGet(int) { return 0; }
static inline void glutEnterGameMode(void) {}
static inline void glutLeaveGameMode(void) {}
static inline void glutIgnoreKeyRepeat(int) {}

template <typename F> static inline void glutKeyboardFunc(F) {}
template <typename F> static inline void glutKeyboardUpFunc(F) {}
template <typename F> static inline void glutSpecialFunc(F) {}
template <typename F> static inline void glutSpecialUpFunc(F) {}
template <typename F> static inline void glutReshapeFunc(F) {}
template <typename F> static inline void glutMotionFunc(F) {}
template <typename F> static inline void glutMouseFunc(F) {}
template <typename F> static inline void glutPassiveMotionFunc(F) {}
template <typename F> static inline void glutDisplayFunc(F) {}
template <typename F> static inline void glutIdleFunc(F) {}

static inline void glutMainLoop(void) {}
static inline void glutFullScreen(void) {}
static inline void glutReshapeWindow(int, int) {}
static inline void glutPostRedisplay(void) {}
static inline void glutSwapBuffers(void) {}

#endif /* __ANDROID__ */
#endif /* ONELIFE_OVERLAY_GL_GLUT_H */
