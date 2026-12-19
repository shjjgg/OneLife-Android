/*
 * GLES1 compatibility shim for the Android port.
 *
 * The upstream minorGems / OneLife fixed-function GL code was written against
 * desktop OpenGL 1.x (double-precision vertices, ortho/frustum doubles,
 * CLAMP, ARB multitexture). Android only exposes OpenGL ES 1.1 / ES 2.0, so
 * this header maps the desktop GL names that the client render path actually
 * uses onto their GLES1 equivalents.
 *
 * It is included only under __ANDROID__, mirroring the existing RASPBIAN
 * branch in minorGems/graphics/openGL/glInclude.h. No game logic or draw
 * calls are rewritten here; this is a header-level name/type translation.
 */
#ifndef ONELIFE_GLES_COMPAT_H
#define ONELIFE_GLES_COMPAT_H

#ifdef __ANDROID__

#include <GLES/gl.h>
#include <GLES/glext.h>

/* Desktop GL type -> GLES1 float type */
#ifndef GLdouble
#define GLdouble GLfloat
#endif

/* Double-precision entry points that do not exist in GLES1 */
#define glClearDepth       glClearDepthf
#define glOrtho            glOrthof
#define glFrustum          glFrustumf
#define glGetDoublev      glGetFloatv

/* Legacy / renamed enums */
#ifndef GL_CLAMP
#define GL_CLAMP           GL_CLAMP_TO_EDGE
#endif
#ifndef GL_SOURCE0_RGB
#define GL_SOURCE0_RGB     GL_SRC0_RGB
#endif
#ifndef GL_SOURCE0_ALPHA
#define GL_SOURCE0_ALPHA   GL_SRC0_ALPHA
#endif

/* ARB multitexture -> core GLES1 multitexture */
#define glActiveTextureARB         glActiveTexture
#define glClientActiveTextureARB   glClientActiveTexture
#define glMultiTexCoord1fARB      glMultiTexCoord1f
#define glMultiTexCoord2fARB       glMultiTexCoord2f
#define glMultiTexCoord3fARB       glMultiTexCoord3f
#define glMultiTexCoord4fARB       glMultiTexCoord4f
#define glMultiTexCoord2dARB       glMultiTexCoord2f

/* Double -> float vertex / texcoord wrappers (GLES1 has no double variants) */
static inline void glVertex2d(GLdouble x, GLdouble y) { glVertex2f((GLfloat)x, (GLfloat)y); }
static inline void glVertex3d(GLdouble x, GLdouble y, GLdouble z) { glVertex3f((GLfloat)x, (GLfloat)y, (GLfloat)z); }
static inline void glTexCoord2d(GLdouble s, GLdouble t) { glTexCoord2f((GLfloat)s, (GLfloat)t); }

/*
 * glPolygonMode is not part of GLES1. It is only referenced by the upstream
 * Raspbian test scene, which is excluded from the client build. Provide a
 * no-op so the header still parses if it is ever pulled in.
 */
#ifndef GL_FILL
#define GL_FILL 1
#endif
#ifndef GL_LINE
#define GL_LINE 2
#endif
static inline void glPolygonMode(GLenum /*face*/, GLenum /*mode*/) {}

#endif /* __ANDROID__ */
#endif /* ONELIFE_GLES_COMPAT_H */
