cmake_minimum_required(VERSION 3.22)
project(onelife C CXX)

# ---------------------------------------------------------------------------
# Paths
# ---------------------------------------------------------------------------
# ONELIFE_UPSTREAM_DIR points at the fetched upstream sources
# (OneLife / OneLifeData7 / minorGems / SDL2 / sdl12-compat).
if(NOT DEFINED ONELIFE_UPSTREAM_DIR)
    set(ONELIFE_UPSTREAM_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../upstream")
endif()
get_filename_component(ONELIFE_UPSTREAM_DIR "${ONELIFE_UPSTREAM_DIR}" ABSOLUTE)
set(SDL2_SOURCE_DIR     "${ONELIFE_UPSTREAM_DIR}/SDL2")
set(SDL12_COMPAT_DIR    "${ONELIFE_UPSTREAM_DIR}/sdl12-compat")
set(GL4ES_DIR           "${ONELIFE_UPSTREAM_DIR}/gl4es")
set(PORT_DIR            "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../port")
get_filename_component(PORT_DIR "${PORT_DIR}" ABSOLUTE)

include(${CMAKE_CURRENT_SOURCE_DIR}/onlife_sources.cmake)

# ---------------------------------------------------------------------------
# SDL2: shared native library (Android video/audio/input/GL backend)
# ---------------------------------------------------------------------------
set(SDL_SHARED ON  CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST   OFF CACHE BOOL "" FORCE)
set(SDL_VULKAN OFF CACHE BOOL "" FORCE)
set(SDL_RENDER_D3D OFF CACHE BOOL "" FORCE)
set(SDL_RENDER_METAL OFF CACHE BOOL "" FORCE)

add_subdirectory("${SDL2_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/SDL2-build")

# ---------------------------------------------------------------------------
# sdl12-compat: official SDL1.2 -> SDL2 bridge (shared libSDL.so)
#
# The game source stays written against the SDL1.2 API. This single-C-file
# compatibility layer translates those calls onto the SDL2 library above.
# ---------------------------------------------------------------------------
add_library(SDL12-compat SHARED
    "${SDL12_COMPAT_DIR}/src/SDL12_compat.c"
)

target_include_directories(SDL12-compat PRIVATE
    "${SDL2_SOURCE_DIR}/include"
    "${SDL12_COMPAT_DIR}/include"
    "${SDL12_COMPAT_DIR}/src"
)

target_compile_definitions(SDL12-compat PRIVATE
    _REENTRANT
    _GNU_SOURCE
)

target_compile_options(SDL12-compat PRIVATE
    -Wno-unused-parameter
    -Wno-unused-variable
    -Wno-deprecated-declarations
)

target_link_libraries(SDL12-compat PRIVATE
    SDL2::SDL2
    dl
)

set_target_properties(SDL12-compat PROPERTIES
    OUTPUT_NAME "SDL"
    POSITION_INDEPENDENT_CODE ON
)

# ---------------------------------------------------------------------------
# gl4es: desktop OpenGL -> OpenGL ES translation layer
#
# The game's fixed-function GL calls (glBegin/glEnd, immediate vertex/color,
# GL_QUADS, double-precision matrices) are translated by gl4es onto an ES2
# backend; SDL2 owns the EGL context.
# ---------------------------------------------------------------------------
set(ANDROID              ON CACHE BOOL "" FORCE)
set(NOX11                ON CACHE BOOL "" FORCE)
set(NO_GBM               ON CACHE BOOL "" FORCE)
set(USE_ANDROID_LOG      ON CACHE BOOL "" FORCE)
set(NO_INIT_CONSTRUCTOR  ON CACHE BOOL "" FORCE)
add_subdirectory("${GL4ES_DIR}" "${CMAKE_BINARY_DIR}/gl4es-build")

# Place gl4es output next to the other game libs so the Android packaging
# step picks it up (gl4es defaults to its own source tree lib/ folder).
# gl4es defaults to a ".so.1" suffix; the Android packaging glob only keeps
# plain "*.so", so force a ".so" soname/output name.
set_target_properties(GL PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    OUTPUT_NAME "GL"
    SUFFIX ".so"
)

# ---------------------------------------------------------------------------
# Game native library -> libmain.so (SDLActivity default main library name)
# ---------------------------------------------------------------------------
# Client sources are listed relative to upstream/OneLife; minorGems sources
# relative to upstream/minorGems. Rewrite them to absolute paths.
set(MAIN_GAME_SOURCES "")
foreach(src IN LISTS ONELIFE_CLIENT_SOURCES)
    list(APPEND MAIN_GAME_SOURCES "${ONELIFE_UPSTREAM_DIR}/OneLife/${src}")
endforeach()
foreach(src IN LISTS MINORGEMS_SOURCES)
    list(APPEND MAIN_GAME_SOURCES "${ONELIFE_UPSTREAM_DIR}/minorGems/${src}")
endforeach()

# Decoupled logging subsystem: its own static library, separate from the
# game/app glue. The main target only links against it.
add_library(oneline-log STATIC
    ${PORT_DIR}/log/oneline_log.cpp
)

add_library(main SHARED
    ${MAIN_GAME_SOURCES}
    # Android port glue (entry, asset extraction, touch controller, context)
    ${PORT_DIR}/android/AndroidMain.cpp
    ${PORT_DIR}/android/AndroidFiles.cpp
    ${PORT_DIR}/touch/TouchController.cpp
    ${PORT_DIR}/gles/GlesContextSetup.cpp
)

set_target_properties(main PROPERTIES
    # C++14: upstream code still uses the `register` storage class.
    CXX_STANDARD 14
    CXX_STANDARD_REQUIRED ON
    POSITION_INDEPENDENT_CODE ON
    LINK_FLAGS "-Wl,-soname,libmain.so"
)

target_include_directories(main PRIVATE
    # Port GL overlay (GLU inline subset / GLUT stubs) wins over gl4es headers.
    "${PORT_DIR}/gles"
    # gl4es desktop GL headers: <GL/gl.h>, <GL/glext.h>
    "${GL4ES_DIR}/include"
    "${ONELIFE_UPSTREAM_DIR}/OneLife/gameSource"
    "${ONELIFE_UPSTREAM_DIR}/OneLife/commonSource"
    # Headers are included as "minorGems/...", so the include root is the
    # upstream parent directory.
    "${ONELIFE_UPSTREAM_DIR}"
    # SDL1.2 headers served by the compatibility layer
    "${SDL12_COMPAT_DIR}/include"
    # SDL2 headers for the handful of port TUs that call SDL2 directly
    "${SDL2_SOURCE_DIR}/include"
    "${PORT_DIR}/android"
    "${PORT_DIR}/touch"
    "${PORT_DIR}/log"
)

target_compile_definitions(main PRIVATE
    ANDROID=1
    GLES=1
    DISABLE_DISCORD=1
)

target_compile_options(main PRIVATE
    -Wno-write-strings
    -Wno-null-pointer-arithmetic
    -Wno-unused-parameter
    -Wno-unused-variable
    -Wno-deprecated-declarations
    -fexceptions
    -frtti
)

target_link_options(main PRIVATE -static-libstdc++)

target_include_directories(oneline-log PRIVATE
    "${PORT_DIR}/log"
    "${PORT_DIR}/gles"
    "${GL4ES_DIR}/include"
    "${ONELIFE_UPSTREAM_DIR}"
)

target_link_libraries(main PRIVATE
    oneline-log
    SDL12-compat
    SDL2::SDL2
    GL
    EGL
    GLESv2
    log
    android
    z
    dl
    m
)
