/*
 * Minimal GLU subset for the Android port.
 *
 * The NDK ships no GLU library. The compiled client only uses
 * gluPerspective, gluLookAt and gluProject; these inline implementations
 * follow the standard GLU matrix formulas and operate on double matrices.
 */
#ifndef ONELIFE_OVERLAY_GL_GLU_H
#define ONELIFE_GLU_GLU_H

#ifdef __ANDROID__

#include <math.h>
#include <GLES/gl.h>

#ifndef GLdouble
#define GLdouble GLfloat
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Column-major 4x4 matrix multiply: result = a * b. */
static inline void onelineMatMultiply(const GLdouble *a, const GLdouble *b,
                                      GLdouble *result) {
    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r < 4; ++r) {
            result[c * 4 + r] =
                a[0 * 4 + r] * b[c * 4 + 0] +
                a[1 * 4 + r] * b[c * 4 + 1] +
                a[2 * 4 + r] * b[c * 4 + 2] +
                a[3 * 4 + r] * b[c * 4 + 3];
        }
    }
}

static inline void gluPerspective(GLdouble fovy, GLdouble aspect,
                                   GLdouble zNear, GLdouble zFar) {
    GLdouble m[16] = {0};
    GLdouble f = 1.0 / tan(fovy * 3.14159265358979323846 / 360.0);
    m[0]  = f / aspect;
    m[5]  = f;
    m[10] = (zFar + zNear) / (zNear - zFar);
    m[11] = -1.0;
    m[14] = (2.0 * zFar * zNear) / (zNear - zFar);

    GLdouble current[16];
    glGetDoublev(GL_PROJECTION_MATRIX, current);
    GLdouble out[16];
    onelineMatMultiply(current, m, out);
    glLoadMatrixd(out);
}

static inline void gluLookAt(GLdouble eyeX, GLdouble eyeY, GLdouble eyeZ,
                             GLdouble centerX, GLdouble centerY, GLdouble centerZ,
                             GLdouble upX, GLdouble upY, GLdouble upZ) {
    /* Forward = eye - center. */
    GLdouble fx = eyeX - centerX, fy = eyeY - centerY, fz = eyeZ - centerZ;
    GLdouble flen = sqrt(fx * fx + fy * fy + fz * fz);
    if (flen == 0.0) { flen = 1.0; }
    fx /= flen; fy /= flen; fz /= flen;

    /* Side = up x forward. */
    GLdouble sx = upY * fz - upZ * fy;
    GLdouble sy = upZ * fx - upX * fz;
    GLdouble sz = upX * fy - upY * fx;
    GLdouble slen = sqrt(sx * sx + sy * sy + sz * sz);
    if (slen == 0.0) { slen = 1.0; }
    sx /= slen; sy /= slen; sz /= slen;

    /* Up = forward x side. */
    GLdouble ux = sy * fz - sz * fy;
    GLdouble uy = sz * fx - sx * fz;
    GLdouble uz = sx * fy - sy * fx;

    GLdouble m[16] = {
        sx,  ux,  -fx, 0.0,
        sy,  uy,  -fy, 0.0,
        sz,  uz,  -fz, 0.0,
        0.0, 0.0, 0.0, 1.0
    };
    m[12] = -(sx * eyeX + sy * eyeY + sz * eyeZ);
    m[13] = -(ux * eyeX + uy * eyeY + uz * eyeZ);
    m[14] = -(fx * eyeX + fy * eyeY + fz * eyeZ);

    GLdouble current[16];
    glGetDoublev(GL_MODELVIEW_MATRIX, current);
    GLdouble out[16];
    onelineMatMultiply(current, m, out);
    glLoadMatrixd(out);
}

static inline int gluProject(GLdouble objX, GLdouble objY, GLdouble objZ,
                             const GLdouble *modelview,
                             const GLdouble *projection,
                             const GLint *viewport,
                             GLdouble *winX, GLdouble *winY, GLdouble *winZ) {
    GLdouble v[4] = {objX, objY, objZ, 1.0};
    GLdouble t[4];
    for (int r = 0; r < 4; ++r) {
        t[r] = modelview[r] * v[0] + modelview[4 + r] * v[1] +
               modelview[8 + r] * v[2] + modelview[12 + r] * v[3];
    }
    GLdouble p[4];
    for (int r = 0; r < 4; ++r) {
        p[r] = projection[r] * t[0] + projection[4 + r] * t[1] +
               projection[8 + r] * t[2] + projection[12 + r] * t[3];
    }
    if (p[3] == 0.0) { return 0; }
    GLdouble ndcX = p[0] / p[3];
    GLdouble ndcY = p[1] / p[3];
    GLdouble ndcZ = p[2] / p[3];
    *winX = viewport[0] + viewport[2] * (ndcX + 1.0) / 2.0;
    *winY = viewport[1] + viewport[3] * (ndcY + 1.0) / 2.0;
    *winZ = (ndcZ + 1.0) / 2.0;
    return 1;
}

#ifdef __cplusplus
}
#endif
#endif /* __ANDROID__ */
#endif /* ONELIFE_OVERLAY_GL_GLU_H */
