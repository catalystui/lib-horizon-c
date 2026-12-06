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
    #endif
}

#endif
