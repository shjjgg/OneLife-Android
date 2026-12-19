/*
 * GLES1 compatibility header for the Android port.
 *
 * Upstream minorGems / OneLife fixed-function GL code was written against
 * desktop OpenGL 1.x. On Android we run an OpenGL ES 1.1 context. This
 * header:
 *   - maps desktop GL type / enum names onto their GLES1 equivalents;
 *   - provides a tiny immediate-mode emulator on top of GLES1 vertex arrays,
 *     because OpenGL ES 1.x removed glBegin/glEnd emission and GL_QUADS.
 *
 * The emulator accumulates vertices between glBegin/glEnd and flushes them
 * with glVertexPointer/glDrawArrays. Quads are expanded to triangle pairs.
 * It is single-threaded, matching the game's render loop.
 */
#ifndef ONELIFE_GLES_COMPAT_H
#define ONELIFE_GLES_COMPAT_H

#ifdef __ANDROID__

#include <GLES/gl.h>
#include <GLES/glext.h>

/* -------------------------------------------------------------------------- */
/* Type / enum mappings                                                        */
/* -------------------------------------------------------------------------- */

#ifndef GLdouble
#define GLdouble GLfloat
#endif

#ifndef GL_QUADS
#define GL_QUADS 7
#endif
#ifndef GL_DOUBLE
#define GL_DOUBLE GL_FLOAT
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

/* glPolygonMode is not part of GLES1 (only referenced by excluded test code). */
#ifndef GL_FILL
#define GL_FILL 1
#endif
#ifndef GL_LINE
#define GL_LINE 2
#endif
static inline void glPolygonMode(GLenum /*face*/, GLenum /*mode*/) {}

/* -------------------------------------------------------------------------- */
/* Double matrix helpers                                                       */
/* -------------------------------------------------------------------------- */

static inline void glLoadMatrixd(const GLdouble *m) {
    GLfloat fm[16];
    for (int i = 0; i < 16; ++i) { fm[i] = (GLfloat)m[i]; }
    glLoadMatrixf(fm);
}
static inline void glMultMatrixd(const GLdouble *m) {
    GLfloat fm[16];
    for (int i = 0; i < 16; ++i) { fm[i] = (GLfloat)m[i]; }
    glMultMatrixf(fm);
}

/* GLU subset (gluPerspective / gluLookAt / gluProject) on top of GLES1. */
#include "GL/glu.h"

/* -------------------------------------------------------------------------- */
/* Immediate-mode emulator                                                     */
/* -------------------------------------------------------------------------- */

namespace oneline_imm {

enum { IMM_CAP = 16384 };

static GLfloat immPos[IMM_CAP * 3];
static GLfloat immTex[IMM_CAP * 2];
static GLint   immCount = 0;
static GLenum  immMode = 0;

static GLfloat curPos[3]  = {0.0f, 0.0f, 0.0f};
static GLfloat curTex[2]  = {0.0f, 0.0f};

static inline void pushVertex(void) {
    if (immCount >= IMM_CAP) { return; }
    int i = immCount++;
    immPos[i * 3 + 0] = curPos[0];
    immPos[i * 3 + 1] = curPos[1];
    immPos[i * 3 + 2] = curPos[2];
    immTex[i * 2 + 0] = curTex[0];
    immTex[i * 2 + 1] = curTex[1];
}

} /* namespace oneline_imm */

static inline void glBegin(GLenum mode) {
    oneline_imm::immCount = 0;
    oneline_imm::immMode  = mode;
    oneline_imm::curTex[0] = 0.0f;
    oneline_imm::curTex[1] = 0.0f;
}

static inline void glVertex2f(GLfloat x, GLfloat y) {
    oneline_imm::curPos[0] = x;
    oneline_imm::curPos[1] = y;
    oneline_imm::curPos[2] = 0.0f;
    oneline_imm::pushVertex();
}
static inline void glVertex3f(GLfloat x, GLfloat y, GLfloat z) {
    oneline_imm::curPos[0] = x;
    oneline_imm::curPos[1] = y;
    oneline_imm::curPos[2] = z;
    oneline_imm::pushVertex();
}
static inline void glVertex2d(GLdouble x, GLdouble y) {
    glVertex2f((GLfloat)x, (GLfloat)y);
}
static inline void glVertex3d(GLdouble x, GLdouble y, GLdouble z) {
    glVertex3f((GLfloat)x, (GLfloat)y, (GLfloat)z);
}

static inline void glTexCoord2f(GLfloat s, GLfloat t) {
    oneline_imm::curTex[0] = s;
    oneline_imm::curTex[1] = t;
}
static inline void glTexCoord2d(GLdouble s, GLdouble t) {
    glTexCoord2f((GLfloat)s, (GLfloat)t);
}

/* glColor3f is not declared by GLES1; route it through the real glColor4f. */
static inline void glColor3f(GLfloat r, GLfloat g, GLfloat b) {
    glColor4f(r, g, b, 1.0f);
}

static inline void glEnd(void) {
    using namespace oneline_imm;
    if (immCount == 0) { return; }

    /* Expand quads to triangle pairs (GL_QUADS is not supported by ES1). */
    static GLfloat outPos[IMM_CAP * 3];
    static GLfloat outTex[IMM_CAP * 2];
    GLenum outMode = immMode;
    GLint outCount = 0;

    if (immMode == GL_QUADS) {
        outMode = GL_TRIANGLES;
        for (int q = 0; q < immCount; q += 4) {
            if (q + 3 >= immCount) { break; }
            const int idx[6] = {q, q + 1, q + 2, q, q + 2, q + 3};
            for (int k = 0; k < 6; ++k) {
                int s = idx[k];
                outPos[outCount * 3 + 0] = immPos[s * 3 + 0];
                outPos[outCount * 3 + 1] = immPos[s * 3 + 1];
                outPos[outCount * 3 + 2] = immPos[s * 3 + 2];
                outTex[outCount * 2 + 0] = immTex[s * 2 + 0];
                outTex[outCount * 2 + 1] = immTex[s * 2 + 1];
                ++outCount;
            }
        }
    } else {
        outCount = immCount;
        for (int i = 0; i < immCount; ++i) {
            outPos[i * 3 + 0] = immPos[i * 3 + 0];
            outPos[i * 3 + 1] = immPos[i * 3 + 1];
            outPos[i * 3 + 2] = immPos[i * 3 + 2];
            outTex[i * 2 + 0] = immTex[i * 2 + 0];
            outTex[i * 2 + 1] = immTex[i * 2 + 1];
        }
    }

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, outPos);
    glTexCoordPointer(2, GL_FLOAT, 0, outTex);
    glDrawArrays(outMode, 0, outCount);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);
}

#endif /* __ANDROID__ */
#endif /* ONELIFE_GLES_COMPAT_H */
