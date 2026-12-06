#include "horapplib.h"
#include "catalyst.hpp"

#if defined(HORAPPLIB_GLFW_OPENGL) && HORAPPLIB_GLFW_OPENGL
    #include "crywnlib.hpp"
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
    HORAPP_CONTEXT_GLFW_OPENGL_RUN_WITH_LAYERS = 0x03,
    HORAPP_CONTEXT_GLFW_OPENGL_QUICK_RUN = 0x04,
    HORAPP_GLFW_ALLOCATE = 0x01,
    HORAPP_GLFW_MONITOR_CREATE = 0x02,
    HORAPP_GLFW_WINDOW_INIT = 0x03,
    HORAPP_GLFW_WINDOW_CREATE = 0x04,
    HORAPP_GLFW_CLOSE_SUBSCRIBE = 0x05,
    HORAPP_GLFW_CONTEXT_ACQUIRE = 0x06,
    HORAPP_GLFW_PROCESS_CAPTURE = 0x07,
    HORAPP_GLFW_THREAD_CREATE = 0x08,
    HORAPP_GLFW_THREAD_START = 0x09,
    HORAPP_GLFW_WINDOW_PUMP = 0x0A,
    HORAPP_GLFW_FRAMEBUFFER = 0x0B,
    HORAPP_GLFW_WINDOW_SHOW = 0x0C,
    HORAPP_GLFW_OWNER_WAIT = 0x0D,
    HORAPP_GLFW_CONTEXT_BIND = 0x0E,
    HORAPP_GLFW_VSYNC = 0x0F,
    HORAPP_GLFW_FRAME_RATE = 0x10,
    HORAPP_GLFW_FRAME = 0x11,
    HORAPP_GLFW_WORKER_READY_WAIT = 0x12,
    HORAPP_GLFW_WORKER_PACE_WAIT = 0x13,
    HORAPP_GLFW_CONTEXT_DETACH = 0x14,
    HORAPP_GLFW_THREAD_JOIN = 0x15,
    HORAPP_GLFW_THREAD_FREE = 0x16,
    HORAPP_GLFW_PROCESS_FREE = 0x17,
    HORAPP_GLFW_CONTEXT_RELEASE = 0x18,
    HORAPP_GLFW_CLOSE_UNSUBSCRIBE = 0x19,
    HORAPP_GLFW_WINDOW_FREE = 0x1A,
    HORAPP_GLFW_MONITOR_FREE = 0x1B,
    HORAPP_GLFW_FREE = 0x1C,
    HORAPP_GLFW_LAYER_CAPACITY = 0x1D,
    HORAPP_GLFW_LAYER_ALLOCATE = 0x1E,
    HORAPP_GLFW_LAYER_REGISTER = 0x1F,
    HORAPP_GLFW_LAYER_UNREGISTER = 0x20,
    HORAPP_GLFW_LAYER_FREE = 0x21,
    HORAPP_GLFW_WORKER_FINISHED_WAIT = 0x22,
    HORAPP_GLFW_QUICK_THREAD_CREATE = 0x23,
    HORAPP_GLFW_QUICK_THREAD_START = 0x24,
    HORAPP_GLFW_QUICK_THREAD_JOIN = 0x25,
    HORAPP_GLFW_QUICK_FINISHED_WAIT = 0x26,
    HORAPP_GLFW_QUICK_THREAD_FREE = 0x27,
    HORAPP_GLFW_NATIVE_GATE_CREATE = 0x28,
    HORAPP_GLFW_NATIVE_GATE_FREE = 0x29
};

struct HORAPPLIB_GLFW_QUICK_APP {
    window::WINDOW* window;
    CRYWNLIB_GLFW_OPENGL_CONTEXT* context;
    PROCESS process;
    THREAD thread;
    THREAD quick_thread;
    HORAPPLIB_GLFW_QUICK_RUN quick_run;
    HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame;
    POINTERW quick_context;
    INT quick_code;
    BOOL quick_exit_requested;
    BOOL quick_created;
    BOOL quick_started;
    BOOL quick_finished;
    MONITOR monitor;
#if defined(HORAPPLIB_SERIALIZE_GLFW_CONTEXT)
    MONITOR native_gate;
    BOOL native_gate_created;
#endif
    LUMRDLIB_PIXEL clear_color;
    const LUMGLLIB_LAYER* startup_layers;
    NUINT startup_count;
    LUMGLLIB_LAYER_ERROR layer_diagnostics;
    POINTERW layer_diagnostic_context;
    BOOL vsync;
    UINT target_fps;
    UINT width;
    UINT height;
    BOOL stop;
    BOOL first_presented;
    BOOL first_window_shown;
    BOOL first_frame_delivered;
    BOOL renderer_ready;
    BOOL worker_finished;
    CATALYST_RESULT worker_result;
    BOOL monitor_created;
    BOOL subscribed;
    BOOL process_captured;
    BOOL thread_created;
    BOOL thread_started;
};

typedef HORAPPLIB_GLFW_QUICK_APP GLFW_OPENGL_APP;

/* A backend whose owner pump updates the worker's drawable needs shared native access. */
static void glfw_opengl_native_lock(GLFW_OPENGL_APP* app) {
#if defined(HORAPPLIB_SERIALIZE_GLFW_CONTEXT)
    cattr_monitor_lock(&app->native_gate);
#else
    (void) app;
#endif
}

static void glfw_opengl_native_unlock(GLFW_OPENGL_APP* app) {
#if defined(HORAPPLIB_SERIALIZE_GLFW_CONTEXT)
    cattr_monitor_unlock(&app->native_gate);
#else
    (void) app;
#endif
}

static void glfw_opengl_stop(GLFW_OPENGL_APP* app) {
    cattr_monitor_lock(&app->monitor);
    app->stop = TRUE;
    cattr_monitor_notify_all(&app->monitor);
    cattr_monitor_unlock(&app->monitor);
}

static void glfw_opengl_request_close(POINTERW context, POINTERW arguments) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    window::WINDOW_CLOSING_ARGS* close = (window::WINDOW_CLOSING_ARGS*) arguments;
    /* GLFW window destruction must wait until the worker stops using its context. */
    close->cancel = TRUE;
    glfw_opengl_stop(app);
}

static CATALYST_RESULT glfw_opengl_make_current(void*) {
    /* The render worker binds its exclusive loan for its entire renderer lifetime. */
    return RESULT(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, HORAPP_GLFW_CONTEXT_BIND, 0);
}

static CATALYST_RESULT glfw_opengl_framebuffer_size(void* context, UINT* width, UINT* height) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    cattr_monitor_lock(&app->monitor);
    *width = app->width;
    *height = app->height;
    cattr_monitor_unlock(&app->monitor);
    return RESULT(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, HORAPP_GLFW_FRAMEBUFFER, 0);
}

static CATALYST_RESULT glfw_opengl_present(void* context) {
    return crywn_glfw_opengl_context_present(((GLFW_OPENGL_APP*) context)->context);
}

static CATALYST_RESULT glfw_opengl_set_vsync(void* context, BOOL enabled) {
    return crywn_glfw_opengl_context_set_vsync(((GLFW_OPENGL_APP*) context)->context, enabled);
}

static CATALYST_RESULT glfw_opengl_get_time(void*, ULONG* ticks, ULONG* frequency) {
    return crywn_glfw_opengl_get_time(ticks, frequency);
}

static CATALYST_RESULT glfw_opengl_first_presented(void* context, UINT, UINT) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    cattr_monitor_lock(&app->monitor);
    app->first_presented = TRUE;
    cattr_monitor_notify_all(&app->monitor);
    cattr_monitor_unlock(&app->monitor);
    return RESULT(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, HORAPP_GLFW_FRAME, 0);
}

static BOOL glfw_opengl_worker_has_frame(POINTERW context) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    if (app->stop) return TRUE;
    if (app->first_frame != 0 && app->first_presented && !app->first_frame_delivered) return app->first_window_shown;
    return app->width != 0 && app->height != 0 ? TRUE : FALSE;
}

static BOOL glfw_opengl_worker_must_stop(POINTERW context) {
    return ((GLFW_OPENGL_APP*) context)->stop;
}

static NUINT glfw_opengl_wait_milliseconds(const LUMGLLIB_RENDERER* renderer) {
    /* Let the worker sleep until Lumen is nearly due without delaying stop. */
    const ULONG maximum = 4;
    if (renderer->wait_ticks == 0) return (NUINT) maximum;
    const ULONG frequency = renderer->tick_frequency;
    const ULONG ticksPerMillisecond = frequency / (ULONG) 1000 + (frequency % (ULONG) 1000 != 0 ? (ULONG) 1 : (ULONG) 0);
    if (ticksPerMillisecond == 0) return 1;
    const ULONG milliseconds = renderer->wait_ticks / ticksPerMillisecond;
    if (milliseconds > maximum) return (NUINT) maximum;
    return milliseconds != 0 ? (NUINT) milliseconds : 1;
}

static void glfw_opengl_step_frames(GLFW_OPENGL_APP* app, LUMGLLIB_RENDERER* renderer, RESULT* selected) {
    CATALYST_RESULT step;
    for (;;) {
        cattr_monitor_lock(&app->monitor);
        step = cattr_monitor_wait(&app->monitor, CATALYST_NUINT_MAX, glfw_opengl_worker_has_frame, app);
        BOOL stop = app->stop;
        BOOL notifyFirst = app->first_frame != 0 && app->first_window_shown && !app->first_frame_delivered ? TRUE : FALSE;
        if (notifyFirst) app->first_frame_delivered = TRUE;
        LUMRDLIB_PIXEL color = app->clear_color;
        cattr_monitor_unlock(&app->monitor);
        if (!record_step(selected, &step, HORAPP_GLFW_WORKER_READY_WAIT)) return;
        if (notifyFirst) {
            /* The owner acknowledged show; do not hold the monitor or drawable gate across the callback. */
            app->first_frame(app, app->quick_context);
            continue;
        }
        if (stop) return;

        glfw_opengl_native_lock(app);
        step = lumgl_renderer_step(renderer, color);
        glfw_opengl_native_unlock(app);
        if (!record_step(selected, &step, HORAPP_GLFW_FRAME)) return;
        if (step.status == STATUS_CODE_SUCCESS_NOOP) {
            /* Lumen owns frame cadence; wait for stop or briefly yield until the next check. */
            cattr_monitor_lock(&app->monitor);
            step = cattr_monitor_wait(&app->monitor, glfw_opengl_wait_milliseconds(renderer), glfw_opengl_worker_must_stop, app);
            cattr_monitor_unlock(&app->monitor);
            if (step.status != STATUS_CODE_ERROR_TIMEOUT && !record_step(selected, &step, HORAPP_GLFW_WORKER_PACE_WAIT)) return;
        }
    }
}

static void glfw_opengl_renderer_ready(GLFW_OPENGL_APP* app) {
    cattr_monitor_lock(&app->monitor);
    app->renderer_ready = TRUE;
    cattr_monitor_notify_all(&app->monitor);
    cattr_monitor_unlock(&app->monitor);
}

static void glfw_opengl_render_frames(GLFW_OPENGL_APP* app, RESULT* selected) {
    LUMGLLIB_SURFACE surface;
    surface.context = app;
    surface.make_current = glfw_opengl_make_current;
    surface.get_framebuffer_size = glfw_opengl_framebuffer_size;
    surface.present = glfw_opengl_present;
    surface.set_vsync = glfw_opengl_set_vsync;
    surface.get_time = glfw_opengl_get_time;

    LUMGLLIB_CALLBACKS callbacks = LUMGLLIB_CALLBACKS();
    callbacks.context = app;
    callbacks.first_present = glfw_opengl_first_presented;

    LUMGLLIB_RENDERER renderer;
    lumgl_renderer_init(&renderer, &surface, &callbacks);
    glfw_opengl_native_lock(app);
    CATALYST_RESULT step = lumgl_renderer_set_vsync(&renderer, app->vsync);
    glfw_opengl_native_unlock(app);
    if (!record_step(selected, &step, HORAPP_GLFW_VSYNC)) return;
    step = lumgl_renderer_set_target_fps(&renderer, app->target_fps);
    if (!record_step(selected, &step, HORAPP_GLFW_FRAME_RATE)) return;

    if (app->startup_count == 0) {
        glfw_opengl_renderer_ready(app);
        glfw_opengl_step_frames(app, &renderer, selected);
        return;
    }

    POINTERW memory;
    step = catmm_alloc(&memory, app->startup_count * (NUINT) sizeof(LUMGLLIB_LAYER));
    if (!record_step(selected, &step, HORAPP_GLFW_LAYER_ALLOCATE)) return;

    LUMGLLIB_LAYER* slots = (LUMGLLIB_LAYER*) memory;
    lumgl_renderer_reserve_layers(&renderer, slots, app->startup_count, app->layer_diagnostics, app->layer_diagnostic_context);

    NUINT registered = 0;
    BOOL ready = TRUE;
    for (NUINT index = 0; index < app->startup_count; ++index) {
        step = lumgl_renderer_register_layer(&renderer, &app->startup_layers[index]);
        if (!record_step(selected, &step, HORAPP_GLFW_LAYER_REGISTER)) {
            ready = FALSE;
            break;
        }
        if (step.status == STATUS_CODE_SUCCESS) ++registered;
    }
    if (ready) {
        glfw_opengl_renderer_ready(app);
        glfw_opengl_step_frames(app, &renderer, selected);
    }

    while (registered != 0) {
        --registered;
        LUMGLLIB_LAYER layer = slots[registered];
        if (!lumgl_renderer_unregister_layer(&renderer, &layer)) {
            step = RESULT(STATUS_CODE_FATAL_INVARIANT_VIOLATION, HORAPP_CONTEXT_GLFW_OPENGL_RUN_WITH_LAYERS, HORAPP_GLFW_LAYER_UNREGISTER, 0);
            record_step(selected, &step, HORAPP_GLFW_LAYER_UNREGISTER);
        }
    }

    step = catmm_free(slots);
    record_step(selected, &step, HORAPP_GLFW_LAYER_FREE);
}

static void glfw_opengl_worker(POINTERW context) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, 0, 0);
    glfw_opengl_native_lock(app);
    CATALYST_RESULT step = crywn_glfw_opengl_context_bind(app->context);
    glfw_opengl_native_unlock(app);
    if (record_step(&selected, &step, HORAPP_GLFW_CONTEXT_BIND)) {
        glfw_opengl_render_frames(app, &selected);
        glfw_opengl_native_lock(app);
        step = crywn_glfw_opengl_context_detach(app->context);
        glfw_opengl_native_unlock(app);
        record_step(&selected, &step, HORAPP_GLFW_CONTEXT_DETACH);
    }

    cattr_monitor_lock(&app->monitor);
    app->worker_result = selected;
    app->worker_finished = TRUE;
    cattr_monitor_notify_all(&app->monitor);
    cattr_monitor_unlock(&app->monitor);
}

static BOOL glfw_opengl_start(GLFW_OPENGL_APP* app, const HORAPPLIB_GLFW_OPENGL_OPTIONS* requested, RESULT* selected) {
    CATALYST_RESULT step = cattr_monitor_create(&app->monitor);
    if (!record_step(selected, &step, HORAPP_GLFW_MONITOR_CREATE)) return FALSE;
    app->monitor_created = TRUE;

#if defined(HORAPPLIB_SERIALIZE_GLFW_CONTEXT)
    step = cattr_monitor_create(&app->native_gate);
    if (!record_step(selected, &step, HORAPP_GLFW_NATIVE_GATE_CREATE)) return FALSE;
    app->native_gate_created = TRUE;
#endif

    CRYWNLIB_WINDOW_OPTIONS options;
    crywn_window_options_init(&options);
    if (requested->title != 0) options.title = requested->title;
    options.width = requested->width;
    options.height = requested->height;
    options.hidden = TRUE;

    step = crywn_window_init(&app->window, &options);
    if (!record_step(selected, &step, HORAPP_GLFW_WINDOW_INIT)) return FALSE;
    step = crywn_glfw_window_create_opengl(app->window);
    if (!record_step(selected, &step, HORAPP_GLFW_WINDOW_CREATE)) return FALSE;
    step = crywn_window_subscribe(app->window, CRYWNLIB_WINDOW_EVENT_CLOSING, (POINTERX) glfw_opengl_request_close, app);
    if (!record_step(selected, &step, HORAPP_GLFW_CLOSE_SUBSCRIBE)) return FALSE;
    app->subscribed = TRUE;

    step = crywn_glfw_opengl_context_acquire(app->window, &app->context);
    if (!record_step(selected, &step, HORAPP_GLFW_CONTEXT_ACQUIRE)) return FALSE;
    step = cattr_process_current(&app->process);
    if (!record_step(selected, &step, HORAPP_GLFW_PROCESS_CAPTURE)) return FALSE;
    app->process_captured = TRUE;
    step = cattr_thread_create(&app->thread, &app->process, (POINTERX) glfw_opengl_worker, app);
    if (!record_step(selected, &step, HORAPP_GLFW_THREAD_CREATE)) return FALSE;
    app->thread_created = TRUE;

    step = cattr_thread_start(&app->thread);
    if (!record_step(selected, &step, HORAPP_GLFW_THREAD_START)) return FALSE;
    app->thread_started = TRUE;
    return TRUE;
}

static void glfw_opengl_quick_request_exit_locked(GLFW_OPENGL_APP* app, INT exit_code) {
    if (!app->quick_exit_requested) {
        app->quick_exit_requested = TRUE;
        app->quick_code = exit_code;
    }
    app->stop = TRUE;
    cattr_monitor_notify_all(&app->monitor);
}

static void glfw_opengl_quick_worker(POINTERW context) {
    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) context;
    INT code = app->quick_run(app, app->quick_context);
    cattr_monitor_lock(&app->monitor);
    if (code != 0) glfw_opengl_quick_request_exit_locked(app, code);
    app->quick_finished = TRUE;
    cattr_monitor_notify_all(&app->monitor);
    cattr_monitor_unlock(&app->monitor);
}

static BOOL glfw_opengl_start_quick_worker(GLFW_OPENGL_APP* app, RESULT* selected) {
    CATALYST_RESULT step = cattr_thread_create(&app->quick_thread, &app->process, (POINTERX) glfw_opengl_quick_worker, app);
    if (!record_step(selected, &step, HORAPP_GLFW_QUICK_THREAD_CREATE)) return FALSE;
    app->quick_created = TRUE;
    step = cattr_thread_start(&app->quick_thread);
    if (!record_step(selected, &step, HORAPP_GLFW_QUICK_THREAD_START)) return FALSE;
    app->quick_started = TRUE;
    return TRUE;
}

static void glfw_opengl_run_owner(GLFW_OPENGL_APP* app, RESULT* selected) {
    BOOL shown = FALSE;
    DISPATCHER* dispatcher = crywn_window_get_dispatcher(app->window);
    for (;;) {
        glfw_opengl_native_lock(app);
        CATALYST_RESULT step = crywn_glfw_opengl_pump(app->window);
        glfw_opengl_native_unlock(app);
        if (!record_step(selected, &step, HORAPP_GLFW_WINDOW_PUMP) || crywn_window_is_closed(app->window)) return;

        cattr_monitor_lock(&app->monitor);
        BOOL stop = app->stop || app->worker_finished ? TRUE : FALSE;
        BOOL presented = app->first_presented;
        BOOL rendererReady = app->renderer_ready;
        cattr_monitor_unlock(&app->monitor);
        if (stop) return;

        UINT width, height;
        glfw_opengl_native_lock(app);
        step = crywn_glfw_opengl_get_framebuffer_size(app->window, &width, &height);
        glfw_opengl_native_unlock(app);
        if (!record_step(selected, &step, HORAPP_GLFW_FRAMEBUFFER)) return;
        cattr_monitor_lock(&app->monitor);
        if (app->width != width || app->height != height) {
            app->width = width;
            app->height = height;
            cattr_monitor_notify_all(&app->monitor);
        }
        cattr_monitor_unlock(&app->monitor);

        if (rendererReady && app->quick_run != 0 && !app->quick_started && !glfw_opengl_start_quick_worker(app, selected)) return;

        if (presented && !shown) {
            glfw_opengl_native_lock(app);
            step = crywn_window_show(app->window);
            glfw_opengl_native_unlock(app);
            if (!record_step(selected, &step, HORAPP_GLFW_WINDOW_SHOW)) return;
            shown = TRUE;
            if (app->first_frame != 0) {
                if (!status_code_is_success(step.status)) return;
                cattr_monitor_lock(&app->monitor);
                app->first_window_shown = TRUE;
                cattr_monitor_notify_all(&app->monitor);
                cattr_monitor_unlock(&app->monitor);
            }
        }

        /* Keep native event delivery independent of any worker-side buffer swap. */
        step = cattr_dispatcher_wait(dispatcher, 4);
        if (step.status != STATUS_CODE_ERROR_TIMEOUT && !record_step(selected, &step, HORAPP_GLFW_OWNER_WAIT)) return;
    }
}

static BOOL glfw_opengl_worker_has_finished(POINTERW context) {
    return ((GLFW_OPENGL_APP*) context)->worker_finished;
}

static BOOL glfw_opengl_quick_has_finished(POINTERW context) {
    return ((GLFW_OPENGL_APP*) context)->quick_finished;
}

static void glfw_opengl_wait_for_borrowed_callbacks(GLFW_OPENGL_APP* app, RESULT* selected, BOOL (*finished_predicate)(POINTERW), OPERATION_CODE operation) {
    /* If the native join fails, do not return while the worker still borrows caller storage. */
    for (;;) {
        cattr_monitor_lock(&app->monitor);
        CATALYST_RESULT step = cattr_monitor_wait(&app->monitor, CATALYST_NUINT_MAX, finished_predicate, app);
        BOOL finished = finished_predicate(app);
        cattr_monitor_unlock(&app->monitor);
        record_step(selected, &step, operation);
        if (finished) return;
    }
}

static void glfw_opengl_release(GLFW_OPENGL_APP* app, RESULT* selected, INT* exit_code) {
    CATALYST_RESULT step;
    BOOL retained = FALSE;
    if (app->thread_started) glfw_opengl_stop(app);
    if (app->quick_started) {
        step = cattr_thread_wait(&app->quick_thread);
        record_step(selected, &step, HORAPP_GLFW_QUICK_THREAD_JOIN);
        if (!status_code_is_success(step.status)) {
            glfw_opengl_wait_for_borrowed_callbacks(app, selected, glfw_opengl_quick_has_finished, HORAPP_GLFW_QUICK_FINISHED_WAIT);
            retained = TRUE;
        }
    }
    if (app->quick_created && !retained) {
        step = cattr_thread_free(&app->quick_thread);
        if (!record_step(selected, &step, HORAPP_GLFW_QUICK_THREAD_FREE)) retained = TRUE;
    }
    if (app->thread_started) {
        step = cattr_thread_wait(&app->thread);
        /* A join failure does not establish that native resources can be released. */
        record_step(selected, &step, HORAPP_GLFW_THREAD_JOIN);
        if (!status_code_is_success(step.status)) {
            if (app->startup_count != 0 || app->first_frame != 0) glfw_opengl_wait_for_borrowed_callbacks(app, selected, glfw_opengl_worker_has_finished, HORAPP_GLFW_WORKER_FINISHED_WAIT);
            if (exit_code != 0) *exit_code = app->quick_code;
            return;
        }
        record_step(selected, &app->worker_result, app->worker_result.operation);
    }
    if (exit_code != 0) *exit_code = app->quick_code;
    if (app->thread_created) {
        step = cattr_thread_free(&app->thread);
        if (!record_step(selected, &step, HORAPP_GLFW_THREAD_FREE)) retained = TRUE;
    }
    if (app->process_captured && !retained) {
        step = cattr_process_free(&app->process);
        if (!record_step(selected, &step, HORAPP_GLFW_PROCESS_FREE)) retained = TRUE;
    }
    if (app->context != 0) {
        step = crywn_glfw_opengl_context_release(app->window, app->context);
        if (!record_step(selected, &step, HORAPP_GLFW_CONTEXT_RELEASE)) return;
    }
    if (app->subscribed) {
        step = crywn_window_unsubscribe(app->window, CRYWNLIB_WINDOW_EVENT_CLOSING, (POINTERX) glfw_opengl_request_close, app);
        record_step(selected, &step, HORAPP_GLFW_CLOSE_UNSUBSCRIBE);
    }
    if (app->window != 0) {
        step = crywn_window_free(app->window);
        /* On an unsafe release, a partially freed window can still own the callback context. */
        if (!record_step(selected, &step, HORAPP_GLFW_WINDOW_FREE)) return;
    }
#if defined(HORAPPLIB_SERIALIZE_GLFW_CONTEXT)
    if (app->native_gate_created) {
        step = cattr_monitor_free(&app->native_gate);
        if (!record_step(selected, &step, HORAPP_GLFW_NATIVE_GATE_FREE)) retained = TRUE;
    }
#endif
    if (app->monitor_created) {
        step = cattr_monitor_free(&app->monitor);
        if (!record_step(selected, &step, HORAPP_GLFW_MONITOR_FREE)) retained = TRUE;
    }
    if (!retained) {
        step = catmm_free(app);
        record_step(selected, &step, HORAPP_GLFW_FREE);
    }
}

static CATALYST_RESULT glfw_opengl_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, const LUMGLLIB_LAYER* layers, NUINT count, LUMGLLIB_LAYER_ERROR diagnostics, POINTERW diagnostic_context, HORAPPLIB_GLFW_QUICK_RUN quick_run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, POINTERW quick_context, INT* exit_code, CONTEXT_CODE context) {
    RESULT selected(STATUS_CODE_SUCCESS, context, 0, 0);
    if (count > CATALYST_NUINT_MAX / (NUINT) sizeof(LUMGLLIB_LAYER)) return RESULT(STATUS_CODE_ERROR_BUFFER_OVERFLOW, context, HORAPP_GLFW_LAYER_CAPACITY, 0);

    POINTERW storage;
    CATALYST_RESULT step = catmm_alloc(&storage, (NUINT) sizeof(GLFW_OPENGL_APP));
    if (!record_step(&selected, &step, HORAPP_GLFW_ALLOCATE)) return selected;

    GLFW_OPENGL_APP* app = (GLFW_OPENGL_APP*) storage;
    GLFW_OPENGL_APP initialized = GLFW_OPENGL_APP();
    *app = initialized;
    app->quick_run = quick_run;
    app->first_frame = first_frame;
    app->quick_context = quick_context;
    app->startup_layers = layers;
    app->startup_count = count;
    app->layer_diagnostics = diagnostics;
    app->layer_diagnostic_context = diagnostic_context;
    app->vsync = options->vsync;
    app->target_fps = options->target_fps;
    app->clear_color.red = options->red;
    app->clear_color.green = options->green;
    app->clear_color.blue = options->blue;
    app->clear_color.alpha = options->alpha;

    if (glfw_opengl_start(app, options, &selected)) glfw_opengl_run_owner(app, &selected);
    glfw_opengl_release(app, &selected, exit_code);
    return selected;
}

CATALYST_RESULT horapp_glfw_opengl_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options) {
    return glfw_opengl_run(options, 0, 0, 0, 0, 0, 0, 0, 0, HORAPP_CONTEXT_GLFW_OPENGL_RUN);
}

CATALYST_RESULT horapp_glfw_opengl_run_with_layers(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, const LUMGLLIB_LAYER* layers, CATALYST_NUINT count, LUMGLLIB_LAYER_ERROR diagnostics, void* diagnostic_context) {
    return glfw_opengl_run(options, layers, count, diagnostics, diagnostic_context, 0, 0, 0, 0, HORAPP_CONTEXT_GLFW_OPENGL_RUN_WITH_LAYERS);
}

CATALYST_RESULT horapp_glfw_opengl_quick_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, HORAPPLIB_GLFW_QUICK_RUN run, void* context, CATALYST_INT* exit_code) {
    return horapp_glfw_opengl_quick_run_with_first_frame(options, run, 0, context, exit_code);
}

CATALYST_RESULT horapp_glfw_opengl_quick_run_with_first_frame(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, HORAPPLIB_GLFW_QUICK_RUN run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code) {
    *exit_code = 0;
    return glfw_opengl_run(options, 0, 0, 0, 0, run, first_frame, context, exit_code, HORAPP_CONTEXT_GLFW_OPENGL_QUICK_RUN);
}

const struct CRYWNLIB_WINDOW* horapp_glfw_quick_get_window(const HORAPPLIB_GLFW_QUICK_APP* app) {
    return app->window;
}

void horapp_glfw_quick_get_framebuffer_size(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_UINT* width, CATALYST_UINT* height) {
    cattr_monitor_lock(&app->monitor);
    *width = app->width;
    *height = app->height;
    cattr_monitor_unlock(&app->monitor);
}

void horapp_glfw_quick_set_clear_color(HORAPPLIB_GLFW_QUICK_APP* app, LUMRDLIB_PIXEL color) {
    cattr_monitor_lock(&app->monitor);
    app->clear_color = color;
    cattr_monitor_unlock(&app->monitor);
}

CATALYST_BOOL horapp_glfw_quick_is_closing(HORAPPLIB_GLFW_QUICK_APP* app) {
    cattr_monitor_lock(&app->monitor);
    BOOL closing = app->stop || app->worker_finished ? TRUE : FALSE;
    cattr_monitor_unlock(&app->monitor);
    return closing;
}

void horapp_glfw_quick_request_exit(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_INT exit_code) {
    cattr_monitor_lock(&app->monitor);
    glfw_opengl_quick_request_exit_locked(app, exit_code);
    cattr_monitor_unlock(&app->monitor);
}

#endif
