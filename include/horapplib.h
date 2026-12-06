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

struct CRYWNLIB_WINDOW;

/** Identifies the running application borrowed by the QuickWindow callback. */
typedef struct HORAPPLIB_GLFW_QUICK_APP HORAPPLIB_GLFW_QUICK_APP;

/** Runs the caller's application body and returns its application exit code. */
typedef CATALYST_INT (*HORAPPLIB_GLFW_QUICK_RUN)(HORAPPLIB_GLFW_QUICK_APP* app, void* context);

/** Runs a QuickWindow application with an optional caller-worker body and an application exit code. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_opengl_quick_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, HORAPPLIB_GLFW_QUICK_RUN run, void* context, CATALYST_INT* exit_code);

/** Runs once on the render worker after the first frame is presented and the window is shown. */
typedef void (*HORAPPLIB_GLFW_QUICK_FIRST_FRAME)(HORAPPLIB_GLFW_QUICK_APP* app, void* context);

/** Runs QuickWindow with an optional one-shot first-frame callback. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_opengl_quick_run_with_first_frame(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, HORAPPLIB_GLFW_QUICK_RUN run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code);

/** Borrows the Crystal window for passive inspection during a QuickWindow callback. */
HORAPPLIB_API const struct CRYWNLIB_WINDOW* horapp_glfw_quick_get_window(const HORAPPLIB_GLFW_QUICK_APP* app);

/** Copies the latest owner-observed framebuffer dimensions. */
HORAPPLIB_API void horapp_glfw_quick_get_framebuffer_size(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_UINT* width, CATALYST_UINT* height);

/** Sets the clear color sampled by the render worker on its next frame. */
HORAPPLIB_API void horapp_glfw_quick_set_clear_color(HORAPPLIB_GLFW_QUICK_APP* app, LUMRDLIB_PIXEL color);

/** Reports whether the application is stopping. */
HORAPPLIB_API CATALYST_BOOL horapp_glfw_quick_is_closing(HORAPPLIB_GLFW_QUICK_APP* app);

/** Requests orderly application exit and records the first requested exit code. */
HORAPPLIB_API void horapp_glfw_quick_request_exit(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_INT exit_code);
#endif

#ifdef __cplusplus
}
#endif

#endif
