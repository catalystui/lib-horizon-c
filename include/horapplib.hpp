#ifndef HORAPPLIB_HPP
#define HORAPPLIB_HPP

#include "catalyst.hpp"
#include "horapplib.h"

namespace catalyst {
    typedef ::HORAPPLIB_STEP APP_STEP;
    typedef ::HORAPPLIB_LIFECYCLE APP_LIFECYCLE;

    inline RESULT app_run(const APP_LIFECYCLE* lifecycle, void* context) {
        return ::horapp_run(lifecycle, context);
    }

    #if defined(HORAPPLIB_GLFW_OPENGL) && HORAPPLIB_GLFW_OPENGL
    typedef ::HORAPPLIB_GLFW_OPENGL_OPTIONS GLFW_OPENGL_OPTIONS;

    inline RESULT glfw_opengl_run(const GLFW_OPENGL_OPTIONS* options) {
        return ::horapp_glfw_opengl_run(options);
    }
    inline RESULT glfw_opengl_run_with_layers(const GLFW_OPENGL_OPTIONS* options, const ::LUMGLLIB_LAYER* layers, NUINT count, ::LUMGLLIB_LAYER_ERROR diagnostics, void* diagnostic_context) {
        return ::horapp_glfw_opengl_run_with_layers(options, layers, count, diagnostics, diagnostic_context);
    }
    typedef ::HORAPPLIB_GLFW_QUICK_APP GLFW_QUICK_APP;
    typedef ::HORAPPLIB_GLFW_QUICK_RUN GLFW_QUICK_RUN;
    typedef ::HORAPPLIB_GLFW_QUICK_FIRST_FRAME GLFW_QUICK_FIRST_FRAME;

    inline RESULT glfw_opengl_quick_run(const GLFW_OPENGL_OPTIONS* options, GLFW_QUICK_RUN run, void* context, INT* exit_code) {
        return ::horapp_glfw_opengl_quick_run(options, run, context, exit_code);
    }

    inline RESULT glfw_opengl_quick_run_with_first_frame(const GLFW_OPENGL_OPTIONS* options, GLFW_QUICK_RUN run, GLFW_QUICK_FIRST_FRAME first_frame, void* context, INT* exit_code) {
        return ::horapp_glfw_opengl_quick_run_with_first_frame(options, run, first_frame, context, exit_code);
    }

    inline const ::CRYWNLIB_WINDOW* glfw_quick_get_window(const GLFW_QUICK_APP* app) {
        return ::horapp_glfw_quick_get_window(app);
    }

    inline void glfw_quick_get_framebuffer_size(GLFW_QUICK_APP* app, UINT* width, UINT* height) {
        ::horapp_glfw_quick_get_framebuffer_size(app, width, height);
    }

    inline void glfw_quick_set_clear_color(GLFW_QUICK_APP* app, ::LUMRDLIB_PIXEL color) {
        ::horapp_glfw_quick_set_clear_color(app, color);
    }

    inline BOOL glfw_quick_is_closing(GLFW_QUICK_APP* app) {
        return ::horapp_glfw_quick_is_closing(app);
    }

    inline void glfw_quick_request_exit(GLFW_QUICK_APP* app, INT exit_code) {
        ::horapp_glfw_quick_request_exit(app, exit_code);
    }
    #endif
}

#endif
