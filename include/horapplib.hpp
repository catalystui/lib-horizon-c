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

    #if defined(HORAPPLIB_COMPOSITION_AVAILABLE) && HORAPPLIB_COMPOSITION_AVAILABLE
    typedef ::HORAPPLIB_APP APP;
    typedef ::HORAPPLIB_APP_RUN APP_RUN;
    typedef ::HORAPPLIB_APP_FIRST_FRAME APP_FIRST_FRAME;
    typedef ::HORAPPLIB_RENDER_COMMAND APP_RENDER_COMMAND;
    typedef ::HORAPPLIB_WINDOW_ROLE APP_WINDOW_ROLE;
    typedef ::HORAPPLIB_SURFACE_ROLE APP_SURFACE_ROLE;
    typedef ::HORAPPLIB_RENDERER_ROLE APP_RENDERER_ROLE;
    typedef ::HORAPPLIB_COMPOSITION APP_COMPOSITION;

    inline RESULT app_run_composed(const APP_COMPOSITION* composition, APP_RUN run, APP_FIRST_FRAME first_frame, void* context, INT* exit_code) {
        return ::horapp_run_composed(composition, run, first_frame, context, exit_code);
    }

    inline RESULT app_run_composed_with_dispatcher(const APP_COMPOSITION* composition, ::CATTRLIB_DISPATCHER* graphics_dispatcher, APP_RUN run, APP_FIRST_FRAME first_frame, void* context, INT* exit_code) {
        return ::horapp_run_composed_with_dispatcher(composition, graphics_dispatcher, run, first_frame, context, exit_code);
    }

    inline RESULT app_run_renderer_command(APP* app, APP_RENDER_COMMAND command, void* context) {
        return ::horapp_app_run_renderer_command(app, command, context);
    }

    inline void app_get_framebuffer_size(APP* app, UINT* width, UINT* height) {
        ::horapp_app_get_framebuffer_size(app, width, height);
    }

    inline BOOL app_is_closing(APP* app) {
        return ::horapp_app_is_closing(app);
    }

    inline void app_request_exit(APP* app, INT exit_code) {
        ::horapp_app_request_exit(app, exit_code);
    }
    #endif

    #if defined(HORAPPLIB_GLFW_OPENGL) && HORAPPLIB_GLFW_OPENGL
    typedef ::HORAPPLIB_GLFW_OPENGL_OPTIONS GLFW_OPENGL_OPTIONS;

    typedef ::HORAPPLIB_GLFW_OPENGL_ADAPTER GLFW_OPENGL_ADAPTER;

    inline RESULT glfw_opengl_adapter_create(GLFW_OPENGL_ADAPTER** adapter, APP_COMPOSITION* composition, const GLFW_OPENGL_OPTIONS* options, const ::LUMGLLIB_LAYER* layers, NUINT count, ::LUMGLLIB_LAYER_ERROR diagnostics, void* diagnostic_context) {
        return ::horapp_glfw_opengl_adapter_create(adapter, composition, options, layers, count, diagnostics, diagnostic_context);
    }

    inline RESULT glfw_opengl_adapter_free(GLFW_OPENGL_ADAPTER* adapter) {
        return ::horapp_glfw_opengl_adapter_free(adapter);
    }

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

    inline RESULT glfw_opengl_quick_run_with_renderer_controls(const GLFW_OPENGL_OPTIONS* options, NUINT layer_capacity, GLFW_QUICK_RUN run, GLFW_QUICK_FIRST_FRAME first_frame, void* context, INT* exit_code) {
        return ::horapp_glfw_opengl_quick_run_with_renderer_controls(options, layer_capacity, run, first_frame, context, exit_code);
    }

    inline RESULT glfw_opengl_quick_run_on_demand(const GLFW_OPENGL_OPTIONS* options, NUINT layer_capacity, GLFW_QUICK_RUN run, GLFW_QUICK_FIRST_FRAME first_frame, void* context, INT* exit_code) {
        return ::horapp_glfw_opengl_quick_run_on_demand(options, layer_capacity, run, first_frame, context, exit_code);
    }

    inline RESULT glfw_quick_register_layer(GLFW_QUICK_APP* app, const ::LUMGLLIB_LAYER* layer) {
        return ::horapp_glfw_quick_register_layer(app, layer);
    }

    inline RESULT glfw_quick_unregister_layer(GLFW_QUICK_APP* app, const ::LUMGLLIB_LAYER* layer, BOOL* removed) {
        return ::horapp_glfw_quick_unregister_layer(app, layer, removed);
    }

    inline RESULT glfw_quick_render(GLFW_QUICK_APP* app) {
        return ::horapp_glfw_quick_render(app);
    }

    inline RESULT glfw_quick_clear(GLFW_QUICK_APP* app, ::LUMRDLIB_PIXEL color, BOOL depth) {
        return ::horapp_glfw_quick_clear(app, color, depth);
    }

    inline RESULT glfw_quick_set_target(GLFW_QUICK_APP* app, const ::CRYWNLIB_WINDOW* window) {
        return ::horapp_glfw_quick_set_target(app, window);
    }


#if CATALYST_SUPPORTS_DOUBLE
    inline RESULT glfw_quick_set_average_timing(GLFW_QUICK_APP* app, BOOL enabled) {
        return ::horapp_glfw_quick_set_average_timing(app, enabled);
    }

    inline RESULT glfw_quick_get_average_timing(GLFW_QUICK_APP* app, DOUBLE* average_ticks, ULONG* frequency) {
        return ::horapp_glfw_quick_get_average_timing(app, average_ticks, frequency);
    }
#endif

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
