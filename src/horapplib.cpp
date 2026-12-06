#include "horapplib.h"
#include "catalyst.hpp"

#if defined(HORAPPLIB_GLFW_OPENGL) && HORAPPLIB_GLFW_OPENGL
    #include "crywnlib.hpp"
    #include "lumgllib.h"
#endif

using namespace catalyst;

enum {
    HORAPP_CONTEXT_RUN = 0x01,
    HORAPP_OPERATION_RUN_SUCCESS = 0x00,
    HORAPP_OPERATION_CREATE_HIDDEN_WINDOW = 0x01,
    HORAPP_OPERATION_CREATE_RENDERER = 0x02,
    HORAPP_OPERATION_PRESENT_FIRST_FRAME = 0x03,
    HORAPP_OPERATION_SHOW_WINDOW = 0x04,
    HORAPP_OPERATION_WAIT_FOR_CLOSE = 0x05,
    HORAPP_OPERATION_DESTROY_RENDERER = 0x06,
    HORAPP_OPERATION_DESTROY_WINDOW = 0x07
};

static BOOL record_step(RESULT* selected, const CATALYST_RESULT* step, OPERATION_CODE operation) {
    if (status_code_is_success(step->status)) return TRUE;

    if (status_code_is_success(selected->status) ||
        (status_code_is_warning(selected->status) && !status_code_is_warning(step->status)) ||
        (!status_code_is_fatal(selected->status) && status_code_is_fatal(step->status))) {
        *selected = RESULT(step->status, selected->context, operation, step->detail);
    }

    return status_code_is_warning(step->status);
}

CATALYST_RESULT horapp_run(const HORAPPLIB_LIFECYCLE* lifecycle, void* context) {
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_RUN, HORAPP_OPERATION_RUN_SUCCESS, 0);
    CATALYST_RESULT step = lifecycle->create_hidden_window(context);
    if (!record_step(&selected, &step, HORAPP_OPERATION_CREATE_HIDDEN_WINDOW)) return selected;

    step = lifecycle->create_renderer(context);
    if (record_step(&selected, &step, HORAPP_OPERATION_CREATE_RENDERER)) {
        step = lifecycle->present_first_frame(context);
        if (record_step(&selected, &step, HORAPP_OPERATION_PRESENT_FIRST_FRAME)) {
            step = lifecycle->show_window(context);
            if (record_step(&selected, &step, HORAPP_OPERATION_SHOW_WINDOW)) {
                step = lifecycle->wait_for_close(context);
                record_step(&selected, &step, HORAPP_OPERATION_WAIT_FOR_CLOSE);
            }
        }

        step = lifecycle->destroy_renderer(context);
        record_step(&selected, &step, HORAPP_OPERATION_DESTROY_RENDERER);
    }

    step = lifecycle->destroy_window(context);
    record_step(&selected, &step, HORAPP_OPERATION_DESTROY_WINDOW);
    return selected;
}

#if defined(HORAPPLIB_GLFW_OPENGL) && HORAPPLIB_GLFW_OPENGL

enum {
    HORAPP_CONTEXT_GLFW_OPENGL_RUN = 0x02,
    HORAPP_GLFW_OPENGL_ERROR_NO_FIRST_PRESENT = 0x01
};

struct GLFW_OPENGL_APP {
    const HORAPPLIB_GLFW_OPENGL_OPTIONS* options;
    window::WINDOW* window;
    LUMGLLIB_RENDERER renderer;
    LUMRDLIB_PIXEL clear_color;
    BOOL close_requested;
    BOOL first_presented;
};

static void glfw_opengl_request_close(POINTERW context, POINTERW arguments) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    window::WINDOW_CLOSING_ARGS* close = (window::WINDOW_CLOSING_ARGS*) arguments;
    /* Keep the native surface alive until the renderer's lifecycle has ended. */
    close->cancel = TRUE;
    app->close_requested = TRUE;
}

static CATALYST_RESULT glfw_opengl_make_current(void* context) {
    return crywn_glfw_opengl_make_current((window::WINDOW*) context);
}

static CATALYST_RESULT glfw_opengl_framebuffer_size(void* context, UINT* width, UINT* height) {
    return crywn_glfw_opengl_get_framebuffer_size((window::WINDOW*) context, width, height);
}

static CATALYST_RESULT glfw_opengl_present(void* context) {
    return crywn_glfw_opengl_present((window::WINDOW*) context);
}

static CATALYST_RESULT glfw_opengl_set_vsync(void* context, BOOL enabled) {
    return crywn_glfw_opengl_set_vsync((window::WINDOW*) context, enabled);
}

static CATALYST_RESULT glfw_opengl_get_time(void*, ULONG* ticks, ULONG* frequency) {
    return crywn_glfw_opengl_get_time(ticks, frequency);
}

static CATALYST_RESULT glfw_opengl_first_presented(void* context, UINT, UINT) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    app->first_presented = TRUE;
    return RESULT(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, HORAPP_OPERATION_PRESENT_FIRST_FRAME, 0);
}

static CATALYST_RESULT glfw_opengl_create_window(void* context) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    CRYWNLIB_WINDOW_OPTIONS options;
    crywn_window_options_init(&options);
    if (app->options->title != 0) options.title = app->options->title;
    options.width = app->options->width;
    options.height = app->options->height;
    options.hidden = TRUE;

    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, HORAPP_OPERATION_CREATE_HIDDEN_WINDOW, 0);
    CATALYST_RESULT step = crywn_window_init(&app->window, &options);
    if (record_step(&selected, &step, HORAPP_OPERATION_CREATE_HIDDEN_WINDOW)) {
        step = crywn_glfw_window_create_opengl(app->window);
        if (record_step(&selected, &step, HORAPP_OPERATION_CREATE_HIDDEN_WINDOW)) {
            step = crywn_window_subscribe(app->window, CRYWNLIB_WINDOW_EVENT_CLOSING, (POINTERX) glfw_opengl_request_close, app);
            if (record_step(&selected, &step, HORAPP_OPERATION_CREATE_HIDDEN_WINDOW)) return selected;
        }
    }

    if (app->window != 0) {
        step = crywn_window_free(app->window);
        record_step(&selected, &step, HORAPP_OPERATION_CREATE_HIDDEN_WINDOW);
        app->window = 0;
    }
    return selected;
}

static CATALYST_RESULT glfw_opengl_create_renderer(void* context) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    LUMGLLIB_SURFACE surface;
    surface.context = app->window;
    surface.make_current = glfw_opengl_make_current;
    surface.get_framebuffer_size = glfw_opengl_framebuffer_size;
    surface.present = glfw_opengl_present;
    surface.set_vsync = glfw_opengl_set_vsync;
    surface.get_time = glfw_opengl_get_time;

    LUMGLLIB_CALLBACKS callbacks = LUMGLLIB_CALLBACKS();
    callbacks.context = app;
    callbacks.first_present = glfw_opengl_first_presented;

    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, HORAPP_OPERATION_CREATE_RENDERER, 0);
    lumgl_renderer_init(&app->renderer, &surface, &callbacks);
    CATALYST_RESULT step = lumgl_renderer_set_vsync(&app->renderer, app->options->vsync);
    if (!record_step(&selected, &step, HORAPP_OPERATION_CREATE_RENDERER)) return selected;
    step = lumgl_renderer_set_target_fps(&app->renderer, app->options->target_fps);
    record_step(&selected, &step, HORAPP_OPERATION_CREATE_RENDERER);
    return selected;
}

static CATALYST_RESULT glfw_opengl_render_first(void* context) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    RESULT step = lumgl_renderer_step(&app->renderer, app->clear_color);
    if (status_code_is_error(step.status) || status_code_is_fatal(step.status)) return step;
    if (!app->first_presented) return RESULT(STATUS_CODE_ERROR_INVALID_STATE, HORAPP_CONTEXT_GLFW_OPENGL_RUN, HORAPP_OPERATION_PRESENT_FIRST_FRAME, HORAPP_GLFW_OPENGL_ERROR_NO_FIRST_PRESENT);
    return step;
}

static CATALYST_RESULT glfw_opengl_show_window(void* context) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    return crywn_window_show(app->window);
}

static NUINT glfw_opengl_wait_milliseconds(const LUMGLLIB_RENDERER* renderer) {
    // Keep native event latency bounded independently of the render rate.
    const ULONG maximum = 4;
    if (renderer->wait_ticks == 0) return (NUINT) maximum;
    const ULONG frequency = renderer->tick_frequency;
    const ULONG ticksPerMillisecond = frequency / (ULONG) 1000 + (frequency % (ULONG) 1000 != 0 ? (ULONG) 1 : (ULONG) 0);
    if (ticksPerMillisecond == 0) return 1;
    const ULONG milliseconds = renderer->wait_ticks / ticksPerMillisecond;
    if (milliseconds > maximum) return (NUINT) maximum;
    return milliseconds != 0 ? (NUINT) milliseconds : 1;
}

static CATALYST_RESULT glfw_opengl_run_frames(void* context) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    DISPATCHER* dispatcher = crywn_window_get_dispatcher(app->window);
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, HORAPP_OPERATION_WAIT_FOR_CLOSE, 0);
    while (!app->close_requested && !crywn_window_is_closed(app->window)) {
        CATALYST_RESULT step = crywn_glfw_opengl_pump(app->window);
        if (!record_step(&selected, &step, HORAPP_OPERATION_WAIT_FOR_CLOSE)) break;
        if (app->close_requested || crywn_window_is_closed(app->window)) break;

        step = lumgl_renderer_step(&app->renderer, app->clear_color);
        if (!record_step(&selected, &step, HORAPP_OPERATION_WAIT_FOR_CLOSE)) break;
        if (step.status == STATUS_CODE_SUCCESS_NOOP) {
            /* Lumen owns the frame deadline; yield instead of spinning until its next check. */
            step = cattr_dispatcher_wait(dispatcher, glfw_opengl_wait_milliseconds(&app->renderer));
            if (step.status != STATUS_CODE_ERROR_TIMEOUT && !record_step(&selected, &step, HORAPP_OPERATION_WAIT_FOR_CLOSE)) break;
        }
    }
    return selected;
}

static CATALYST_RESULT glfw_opengl_destroy_renderer(void* context) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    /* The Lumen clear-only renderer owns no OpenGL objects. */
    app->renderer = LUMGLLIB_RENDERER();
    return RESULT(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, HORAPP_OPERATION_DESTROY_RENDERER, 0);
}

static CATALYST_RESULT glfw_opengl_destroy_window(void* context) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, HORAPP_OPERATION_DESTROY_WINDOW, 0);
    CATALYST_RESULT step = crywn_window_unsubscribe(app->window, CRYWNLIB_WINDOW_EVENT_CLOSING, (POINTERX) glfw_opengl_request_close, app);
    record_step(&selected, &step, HORAPP_OPERATION_DESTROY_WINDOW);
    step = crywn_window_free(app->window);
    record_step(&selected, &step, HORAPP_OPERATION_DESTROY_WINDOW);
    return selected;
}

CATALYST_RESULT horapp_glfw_opengl_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options) {
    const HORAPPLIB_LIFECYCLE lifecycle = {
        glfw_opengl_create_window,
        glfw_opengl_create_renderer,
        glfw_opengl_render_first,
        glfw_opengl_show_window,
        glfw_opengl_run_frames,
        glfw_opengl_destroy_renderer,
        glfw_opengl_destroy_window
    };
    GLFW_OPENGL_APP app = GLFW_OPENGL_APP();
    app.options = options;
    app.clear_color.red = options->red;
    app.clear_color.green = options->green;
    app.clear_color.blue = options->blue;
    app.clear_color.alpha = options->alpha;

    RESULT run = horapp_run(&lifecycle, &app);
    return RESULT(run.status, HORAPP_CONTEXT_GLFW_OPENGL_RUN, run.operation, run.detail);
}

#endif
