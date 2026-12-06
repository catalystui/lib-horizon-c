#ifndef HORAPPLIB_H
#define HORAPPLIB_H

#include "catalyst.h"

#if defined(HORAPPLIB_GLFW_OPENGL) && HORAPPLIB_GLFW_OPENGL
    #include "lumgllib.h"
#endif

#if defined(_WIN32)
    #if defined(HORAPPLIB_EXPORTS)
        #define HORAPPLIB_API __declspec(dllexport)
    #elif defined(HORAPPLIB_USE_DLL)
        #define HORAPPLIB_API __declspec(dllimport)
    #else
        #define HORAPPLIB_API
    #endif
#else
    #define HORAPPLIB_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef CATALYST_RESULT (*HORAPPLIB_STEP)(void* context);

typedef struct HORAPPLIB_LIFECYCLE {
    HORAPPLIB_STEP create_hidden_window;
    HORAPPLIB_STEP create_renderer;
    HORAPPLIB_STEP present_first_frame;
    HORAPPLIB_STEP show_window;
    HORAPPLIB_STEP wait_for_close;
    HORAPPLIB_STEP destroy_renderer;
    HORAPPLIB_STEP destroy_window;
} HORAPPLIB_LIFECYCLE;

/** Runs a single-window application from hidden creation through reverse-order teardown. */
HORAPPLIB_API CATALYST_RESULT horapp_run(const HORAPPLIB_LIFECYCLE* lifecycle, void* context);

#if defined(HORAPPLIB_GLFW_OPENGL) && HORAPPLIB_GLFW_OPENGL
typedef struct HORAPPLIB_GLFW_OPENGL_OPTIONS {
    CATALYST_UTF8 title;
    CATALYST_UINT width;
    CATALYST_UINT height;
    CATALYST_BYTE red;
    CATALYST_BYTE green;
    CATALYST_BYTE blue;
    CATALYST_BYTE alpha;
    CATALYST_BOOL vsync;
    CATALYST_UINT target_fps;
} HORAPPLIB_GLFW_OPENGL_OPTIONS;

/** Runs a GLFW window with continuous OpenGL rendering until close. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_opengl_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options);

/** Runs a GLFW/OpenGL window with ordered layers registered by its render worker. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_opengl_run_with_layers(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, const LUMGLLIB_LAYER* layers, CATALYST_NUINT count, LUMGLLIB_LAYER_ERROR diagnostics, void* diagnostic_context);
#endif

#ifdef __cplusplus
}
#endif

#endif
