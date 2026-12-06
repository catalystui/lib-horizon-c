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

#if defined(HORAPPLIB_COMPOSITION_AVAILABLE) && HORAPPLIB_COMPOSITION_AVAILABLE

/** Identifies a running composed application for its borrowed callbacks. */
typedef struct HORAPPLIB_APP HORAPPLIB_APP;
struct CATTRLIB_DISPATCHER;

typedef CATALYST_INT (*HORAPPLIB_APP_RUN)(HORAPPLIB_APP* app, void* context);
typedef void (*HORAPPLIB_APP_FIRST_FRAME)(HORAPPLIB_APP* app, void* context);

/** Performs one application-requested command on the active render worker. */
typedef CATALYST_RESULT (*HORAPPLIB_RENDER_COMMAND)(void* renderer, void* context, CATALYST_UINT width, CATALYST_UINT height, CATALYST_BOOL* presented);

/** Describes owner-thread window creation, event service, and cleanup. */
typedef struct HORAPPLIB_WINDOW_ROLE {
    void* context;
    CATALYST_RESULT (*open)(void* context, HORAPPLIB_APP* app, void** window);
    CATALYST_RESULT (*poll)(void* window, CATALYST_BOOL* closed, CATALYST_UINT* width, CATALYST_UINT* height);
    HORAPPLIB_STEP show;
    CATALYST_RESULT (*wait)(void* window, CATALYST_NUINT milliseconds);
    CATALYST_RESULT (*close)(void* context, void* window);
} HORAPPLIB_WINDOW_ROLE;

/** Describes the owner-thread connector and its render-thread binding. */
typedef struct HORAPPLIB_SURFACE_ROLE {
    void* context;
    CATALYST_RESULT (*connect)(void* context, void* window, void** surface);
    HORAPPLIB_STEP bind;
    HORAPPLIB_STEP unbind;
    CATALYST_RESULT (*disconnect)(void* context, void* window, void* surface);
} HORAPPLIB_SURFACE_ROLE;

/** Describes the render-thread renderer and presentation. */
typedef struct HORAPPLIB_RENDERER_ROLE {
    void* context;
    CATALYST_RESULT (*start)(void* context, void* surface, HORAPPLIB_APP* app, void** renderer);
    CATALYST_RESULT (*frame)(void* renderer, CATALYST_UINT width, CATALYST_UINT height, CATALYST_BOOL* presented, CATALYST_NUINT* wait_milliseconds);
    HORAPPLIB_STEP stop;
} HORAPPLIB_RENDERER_ROLE;

/** Composes a caller-selected window, surface connector, and renderer. */
typedef struct HORAPPLIB_COMPOSITION {
    HORAPPLIB_WINDOW_ROLE window;
    HORAPPLIB_SURFACE_ROLE surface;
    HORAPPLIB_RENDERER_ROLE renderer;
    CATALYST_BOOL serialize_native;
} HORAPPLIB_COMPOSITION;

/** Runs the supplied roles with owner, renderer, and optional application workers. */
HORAPPLIB_API CATALYST_RESULT horapp_run_composed(const HORAPPLIB_COMPOSITION* composition, HORAPPLIB_APP_RUN run, HORAPPLIB_APP_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code);

/** Runs a composed application with graphics on a borrowed Core dispatcher. */
HORAPPLIB_API CATALYST_RESULT horapp_run_composed_with_dispatcher(const HORAPPLIB_COMPOSITION* composition, struct CATTRLIB_DISPATCHER* graphics_dispatcher, HORAPPLIB_APP_RUN run, HORAPPLIB_APP_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code);

/** Runs an application-body command synchronously between render frames. */
HORAPPLIB_API CATALYST_RESULT horapp_app_run_renderer_command(HORAPPLIB_APP* app, HORAPPLIB_RENDER_COMMAND command, void* context);

/** Copies the most recent owner-observed framebuffer dimensions. */
HORAPPLIB_API void horapp_app_get_framebuffer_size(HORAPPLIB_APP* app, CATALYST_UINT* width, CATALYST_UINT* height);

/** Reports whether the composed application is stopping. */
HORAPPLIB_API CATALYST_BOOL horapp_app_is_closing(HORAPPLIB_APP* app);

/** Requests an orderly stop with the first explicitly requested application exit code. */
HORAPPLIB_API void horapp_app_request_exit(HORAPPLIB_APP* app, CATALYST_INT exit_code);
#endif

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

/** Owns the native role state needed by a caller-owned composition table. */
typedef struct HORAPPLIB_GLFW_OPENGL_ADAPTER HORAPPLIB_GLFW_OPENGL_ADAPTER;

/** Creates reusable GLFW/OpenGL roles in caller-owned table storage. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_opengl_adapter_create(HORAPPLIB_GLFW_OPENGL_ADAPTER** adapter, HORAPPLIB_COMPOSITION* composition, const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, const LUMGLLIB_LAYER* layers, CATALYST_NUINT count, LUMGLLIB_LAYER_ERROR diagnostics, void* diagnostic_context);

/** Releases adapter state after all runs borrowing its roles have returned. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_opengl_adapter_free(HORAPPLIB_GLFW_OPENGL_ADAPTER* adapter);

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

/** Runs QuickWindow with application-thread render controls and bounded dynamic layer storage. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_opengl_quick_run_with_renderer_controls(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, CATALYST_NUINT layer_capacity, HORAPPLIB_GLFW_QUICK_RUN run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code);

/** Runs GLFW/OpenGL QuickWindow with on-demand frame scheduling. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_opengl_quick_run_on_demand(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, CATALYST_NUINT layer_capacity, HORAPPLIB_GLFW_QUICK_RUN run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code);

/** Synchronously appends a layer to the active renderer from the QuickWindow body. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_quick_register_layer(HORAPPLIB_GLFW_QUICK_APP* app, const LUMGLLIB_LAYER* layer);

/** Synchronously removes a layer from the active renderer from the QuickWindow body. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_quick_unregister_layer(HORAPPLIB_GLFW_QUICK_APP* app, const LUMGLLIB_LAYER* layer, CATALYST_BOOL* removed);

/** Renders and presents an immediate frame on the active QuickWindow renderer. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_quick_render(HORAPPLIB_GLFW_QUICK_APP* app);

/** Immediately clears and presents color and optionally depth without drawing layers. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_quick_clear(HORAPPLIB_GLFW_QUICK_APP* app, LUMRDLIB_PIXEL color, CATALYST_BOOL depth);

/** Selects a borrowed GLFW OpenGL window as the QuickWindow render target or detaches the renderer. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_quick_set_target(HORAPPLIB_GLFW_QUICK_APP* app, const struct CRYWNLIB_WINDOW* window);

#if CATALYST_SUPPORTS_DOUBLE
/** Enables or disables frame timing from the QuickWindow body. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_quick_set_average_timing(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_BOOL enabled);

/** Retrieves average frame ticks and clock frequency from the QuickWindow body. */
HORAPPLIB_API CATALYST_RESULT horapp_glfw_quick_get_average_timing(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_DOUBLE* average_ticks, CATALYST_ULONG* frequency);
#endif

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
