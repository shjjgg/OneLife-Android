/*
 * Android GL compatibility shim — now a thin placeholder.
 *
 * The game's fixed-function desktop OpenGL calls are translated to OpenGL ES
 * by gl4es (see upstream/gl4es, linked as the `GL` CMake target). Desktop GL
 * prototypes and enums come from gl4es's <GL/gl.h>; this header exists only
 * so the upstream glInclude.h Android branch has a stable include target.
 *
 * Anything still missing here should be added as an explicit mapping rather
 * than re-declaring GL entry points that gl4es already provides.
 */
#ifndef ONELIFE_GLES_COMPAT_H
#define ONELIFE_GLES_COMPAT_H

#ifdef __ANDROID__
#include <GL/gl.h>
#include <GL/glu.h>
#endif

#endif /* ONELIFE_GLES_COMPAT_H */
