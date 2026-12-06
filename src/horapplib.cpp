#include "horapplib.h"
#include "catalyst.hpp"

#if defined(HORAPPLIB_COMPOSITION_AVAILABLE) && HORAPPLIB_COMPOSITION_AVAILABLE
    #include "catmmlib.hpp"
    #include "cattrlib.hpp"
#endif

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

#if defined(HORAPPLIB_COMPOSITION_AVAILABLE) && HORAPPLIB_COMPOSITION_AVAILABLE

enum {
    HORAPP_CONTEXT_GLFW_OPENGL_RUN = 0x02,
    HORAPP_CONTEXT_GLFW_OPENGL_RUN_WITH_LAYERS = 0x03,
    HORAPP_CONTEXT_GLFW_OPENGL_QUICK_RUN = 0x04,
    HORAPP_CONTEXT_COMPOSED = 0x05,
    HORAPP_CONTEXT_GLFW_ADAPTER_CREATE = 0x06,
    HORAPP_CONTEXT_GLFW_ADAPTER_FREE = 0x07,
    HORAPP_CONTEXT_RENDER_COMMAND = 0x08,
    HORAPP_CONTEXT_GLFW_LAYER_REGISTER = 0x09,
    HORAPP_CONTEXT_GLFW_LAYER_UNREGISTER = 0x0A,
    HORAPP_CONTEXT_GLFW_RENDER_NOW = 0x0B,
    HORAPP_CONTEXT_GLFW_CLEAR_NOW = 0x0C,
    HORAPP_CONTEXT_GLFW_QUICK_RENDER_CONTROLS = 0x0D,
    HORAPP_CONTEXT_GLFW_TARGET = 0x0E,
    HORAPP_CONTEXT_GLFW_QUICK_ON_DEMAND = 0x12,
    HORAPP_CONTEXT_GLFW_TIMING_SET = 0x13,
    HORAPP_CONTEXT_GLFW_TIMING_GET = 0x14,
    HORAPP_CONTEXT_COMPOSED_DISPATCHER = 0x15,
    HORAPP_TARGET_PREPARE = 0x01,
    HORAPP_TARGET_SWAP = 0x02,
    HORAPP_TARGET_RETIRE = 0x03,
    HORAPP_TARGET_UNCHANGED = 0x04,
    HORAPP_TARGET_SUCCESS = 0x05,
    HORAPP_TARGET_MEASURE = 0x06,
    HORAPP_TARGET_ACQUIRE = 0x07,
    HORAPP_TARGET_DETACH = 0x08,
    HORAPP_TARGET_BIND = 0x09,
    HORAPP_TARGET_INSTALL = 0x0A,
    HORAPP_TARGET_ROLLBACK = 0x0B,
    HORAPP_TARGET_SLOT = 0x0C,

    HORAPP_COMMAND_UNAVAILABLE = 0x01,
    HORAPP_COMMAND_CANCELLED = 0x02,
    HORAPP_COMMAND_WAIT_ERROR = 0x03,
    HORAPP_COMMAND_COMPLETE = 0x04,
    HORAPP_GLFW_ADAPTER_CAPACITY = 0x01,
    HORAPP_GLFW_ADAPTER_ALLOCATE = 0x02,
    HORAPP_GLFW_ADAPTER_RELEASE = 0x01,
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
    HORAPP_GLFW_NATIVE_GATE_FREE = 0x29,
    HORAPP_RENDERER_START = 0x2A,
    HORAPP_RENDERER_STOP = 0x2B,
    HORAPP_GRAPHICS_OWNER_CAPTURE = 0x2C,
    HORAPP_GRAPHICS_OWNER_FREE = 0x2D,
    HORAPP_GRAPHICS_INITIAL_POLL = 0x2E,
    HORAPP_GRAPHICS_POLL = 0x2F,
    HORAPP_GRAPHICS_DRAIN_POLL = 0x30,
    HORAPP_GRAPHICS_DRAIN_WAIT = 0x31,
    HORAPP_GRAPHICS_BIND_DISPATCH = 0x32,
    HORAPP_GRAPHICS_START_DISPATCH = 0x33,
    HORAPP_GRAPHICS_FRAME_DISPATCH = 0x34,
    HORAPP_GRAPHICS_FIRST_DISPATCH = 0x35,
    HORAPP_GRAPHICS_COMMAND_DISPATCH = 0x36,
    HORAPP_GRAPHICS_STOP_DISPATCH = 0x37,
    HORAPP_GRAPHICS_DETACH_DISPATCH = 0x38
};

struct RENDER_REQUEST {
    HORAPPLIB_RENDER_COMMAND run;
    POINTERW context;
    BOOL taken;
    BOOL completed;
    CATALYST_RESULT result;
};

struct HORAPPLIB_APP {
    void* window;
    void* surface;
    const HORAPPLIB_COMPOSITION* composition;
    PROCESS process;
    DISPATCHER* graphics_dispatcher;
    BOOL graphics_on_owner;
    THREAD render_thread;
    THREAD app_thread;
    HORAPPLIB_APP_RUN run;
    HORAPPLIB_APP_FIRST_FRAME first_frame;
    POINTERW context;
    INT exit_code;
    MONITOR monitor;
    MONITOR native_gate;
    UINT width;
    UINT height;
    BYTE red, green, blue, alpha;
    BOOL built_in_adapter;
    BOOL on_demand;
    BOOL frame_requested;
    BOOL exit_requested;
    BOOL stop;
    BOOL first_presented;
    BOOL shown;
    BOOL first_notified;
    BOOL renderer_ready;
    BOOL render_finished;
    BOOL app_finished;
    BOOL surface_detach_failed;
    BOOL monitor_created;
    BOOL gate_created;
    BOOL window_opened;
    BOOL surface_connected;
    BOOL process_captured;
    BOOL render_created;
    BOOL render_started;
    BOOL app_created;
    BOOL app_started;
    RENDER_REQUEST* pending;
    RENDER_REQUEST* pending_owner;
    const void* frame_window;
    CATALYST_RESULT render_result;
};

static BOOL role_step(HORAPPLIB_APP* app, RESULT* selected, const CATALYST_RESULT* step, OPERATION_CODE operation) {
    return record_step(selected, step, app->built_in_adapter && step->operation != 0 ? step->operation : operation);
}

static void native_lock(HORAPPLIB_APP* app) {
    if (app->gate_created) cattr_monitor_lock(&app->native_gate);
}

static void native_unlock(HORAPPLIB_APP* app) {
    if (app->gate_created) cattr_monitor_unlock(&app->native_gate);
}

static void stop_app(HORAPPLIB_APP* app) {
    cattr_monitor_lock(&app->monitor);
    app->stop = TRUE;
    cattr_monitor_notify_all(&app->monitor);
    cattr_monitor_unlock(&app->monitor);
}

static BOOL render_ready_to_step(POINTERW context) {
    HORAPPLIB_APP* app = (HORAPPLIB_APP*) context;
    if (app->stop) return TRUE;
    if (app->first_frame != 0 && app->first_presented && !app->first_notified) return app->shown;
    return app->pending != 0 || (app->width != 0 && app->height != 0 && (!app->on_demand || app->frame_requested)) ? TRUE : FALSE;
}

static BOOL render_has_work(POINTERW context) {
    HORAPPLIB_APP* app = (HORAPPLIB_APP*) context;
    return app->stop || app->pending != 0 ? TRUE : FALSE;
}

static void publish_first_present_locked(HORAPPLIB_APP* app, BOOL presented) {
    if (presented && !app->first_presented) {
        app->first_presented = TRUE;
        cattr_monitor_notify_all(&app->monitor);
    }
}

static void run_render_request(HORAPPLIB_APP* app, void* renderer, RENDER_REQUEST* request, UINT width, UINT height) {
    BOOL presented = FALSE;
    native_lock(app);
    const CATALYST_RESULT step = request->run(renderer, request->context, width, height, &presented);
    native_unlock(app);

    cattr_monitor_lock(&app->monitor);
    if (status_code_is_success(step.status) || status_code_is_warning(step.status)) publish_first_present_locked(app, presented);
    request->result = step;
    request->completed = TRUE;
    cattr_monitor_notify_all(&app->monitor);
    cattr_monitor_unlock(&app->monitor);
}

struct GRAPHICS_INVOCATION {
    HORAPPLIB_APP* app;
    void* renderer;
    RENDER_REQUEST* request;
    UINT width;
    UINT height;
    BOOL presented;
    NUINT wait_milliseconds;
    BOOL invoked;
    CATALYST_RESULT result;
};

static void graphics_bind(POINTERW context) {
    GRAPHICS_INVOCATION* call = (GRAPHICS_INVOCATION*) context;
    native_lock(call->app);
    call->result = call->app->composition->surface.bind(call->app->surface);
    native_unlock(call->app);
    call->invoked = TRUE;
}

static void graphics_start(POINTERW context) {
    GRAPHICS_INVOCATION* call = (GRAPHICS_INVOCATION*) context;
    const HORAPPLIB_RENDERER_ROLE* renderer = &call->app->composition->renderer;
    native_lock(call->app);
    call->result = renderer->start(renderer->context, call->app->surface, call->app, &call->renderer);
    native_unlock(call->app);
    call->invoked = TRUE;
}

static void graphics_frame(POINTERW context) {
    GRAPHICS_INVOCATION* call = (GRAPHICS_INVOCATION*) context;
    native_lock(call->app);
    call->result = call->app->composition->renderer.frame(call->renderer, call->width, call->height, &call->presented, &call->wait_milliseconds);
    native_unlock(call->app);
    call->invoked = TRUE;
}

static void graphics_first(POINTERW context) {
    HORAPPLIB_APP* app = ((GRAPHICS_INVOCATION*) context)->app;
    app->first_frame(app, app->context);
}

static void graphics_command(POINTERW context) {
    GRAPHICS_INVOCATION* call = (GRAPHICS_INVOCATION*) context;
    run_render_request(call->app, call->renderer, call->request, call->width, call->height);
    /* Completing the request may let its waiting body release its storage. */
    call->invoked = TRUE;
}

static void graphics_stop(POINTERW context) {
    GRAPHICS_INVOCATION* call = (GRAPHICS_INVOCATION*) context;
    native_lock(call->app);
    call->result = call->app->composition->renderer.stop(call->renderer);
    native_unlock(call->app);
    call->invoked = TRUE;
}

static void graphics_detach(POINTERW context) {
    GRAPHICS_INVOCATION* call = (GRAPHICS_INVOCATION*) context;
    native_lock(call->app);
    call->result = call->app->composition->surface.unbind(call->app->surface);
    native_unlock(call->app);
    call->invoked = TRUE;
}

static BOOL graphics_dispatch(GRAPHICS_INVOCATION* call, void (*operation)(POINTERW), RESULT* selected, OPERATION_CODE code) {
    call->invoked = FALSE;
    DISPATCHER* dispatcher = call->app->graphics_dispatcher;
    if (dispatcher == 0) {
        operation(call);
        return TRUE;
    }
    const RESULT submitted = cattr_dispatcher_submit(dispatcher, (POINTERX) operation, call, TRUE, CATALYST_NUINT_MAX);
    const BOOL completed = record_step(selected, &submitted, code);
    if (!completed && !call->invoked && call->request != 0) {
        cattr_monitor_lock(&call->app->monitor);
        call->request->result = submitted;
        call->request->completed = TRUE;
        cattr_monitor_notify_all(&call->app->monitor);
        cattr_monitor_unlock(&call->app->monitor);
    }
    return completed;
}

static void render_frames(HORAPPLIB_APP* app, GRAPHICS_INVOCATION* call, RESULT* selected) {
    for (;;) {
        cattr_monitor_lock(&app->monitor);
        CATALYST_RESULT step = cattr_monitor_wait(&app->monitor, CATALYST_NUINT_MAX, render_ready_to_step, app);
        BOOL stop = app->stop;
        BOOL notify_first = app->first_frame != 0 && app->shown && !app->first_notified ? TRUE : FALSE;
        if (notify_first) app->first_notified = TRUE;
        RENDER_REQUEST* request = 0;
        if (status_code_is_success(step.status) && !notify_first && !stop && app->pending != 0) {
            request = app->pending;
            app->pending = 0;
            request->taken = TRUE;
        }
        if (app->on_demand && status_code_is_success(step.status) && !notify_first && !stop && request == 0) app->frame_requested = FALSE;
        UINT width = app->width;
        UINT height = app->height;
        cattr_monitor_unlock(&app->monitor);
        if (!record_step(selected, &step, HORAPP_GLFW_WORKER_READY_WAIT)) return;
        if (notify_first) {
            if (!graphics_dispatch(call, graphics_first, selected, HORAPP_GRAPHICS_FIRST_DISPATCH)) return;
            continue;
        }
        if (stop) return;
        call->width = width;
        call->height = height;
        if (request != 0) {
            call->request = request;
            const BOOL completed = graphics_dispatch(call, graphics_command, selected, HORAPP_GRAPHICS_COMMAND_DISPATCH);
            call->request = 0;
            if (!completed) return;
            continue;
        }

        call->presented = FALSE;
        call->wait_milliseconds = 0;
        if (!graphics_dispatch(call, graphics_frame, selected, HORAPP_GRAPHICS_FRAME_DISPATCH)) return;
        if (!role_step(app, selected, &call->result, HORAPP_GLFW_FRAME)) return;
        if (call->presented) {
            cattr_monitor_lock(&app->monitor);
            publish_first_present_locked(app, call->presented);
            cattr_monitor_unlock(&app->monitor);
        }
        if (call->wait_milliseconds != 0) {
            cattr_monitor_lock(&app->monitor);
            step = cattr_monitor_wait(&app->monitor, call->wait_milliseconds, render_has_work, app);
            cattr_monitor_unlock(&app->monitor);
            if (step.status != STATUS_CODE_ERROR_TIMEOUT && !record_step(selected, &step, HORAPP_GLFW_WORKER_PACE_WAIT)) return;
        }
    }
}

static void render_worker(POINTERW context) {
    HORAPPLIB_APP* app = (HORAPPLIB_APP*) context;
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_COMPOSED, 0, 0);
    GRAPHICS_INVOCATION call = GRAPHICS_INVOCATION();
    call.app = app;
    const BOOL bind_dispatched = graphics_dispatch(&call, graphics_bind, &selected, HORAPP_GRAPHICS_BIND_DISPATCH);
    const BOOL bound = call.invoked && role_step(app, &selected, &call.result, HORAPP_GLFW_CONTEXT_BIND) ? TRUE : FALSE;
    if (bind_dispatched && bound) {
        const BOOL start_dispatched = graphics_dispatch(&call, graphics_start, &selected, HORAPP_GRAPHICS_START_DISPATCH);
        const BOOL started = call.invoked && role_step(app, &selected, &call.result, HORAPP_RENDERER_START) ? TRUE : FALSE;
        if (start_dispatched && started) {
            cattr_monitor_lock(&app->monitor);
            app->renderer_ready = TRUE;
            cattr_monitor_notify_all(&app->monitor);
            cattr_monitor_unlock(&app->monitor);
            render_frames(app, &call, &selected);
        }
        if (started) {
            graphics_dispatch(&call, graphics_stop, &selected, HORAPP_GRAPHICS_STOP_DISPATCH);
            if (call.invoked) role_step(app, &selected, &call.result, HORAPP_RENDERER_STOP);
        }
    }
    if (bound) {
        graphics_dispatch(&call, graphics_detach, &selected, HORAPP_GRAPHICS_DETACH_DISPATCH);
        if (!call.invoked || !role_step(app, &selected, &call.result, HORAPP_GLFW_CONTEXT_DETACH)) app->surface_detach_failed = TRUE;
    }

    cattr_monitor_lock(&app->monitor);
    app->render_result = selected;
    app->render_finished = TRUE;
    cattr_monitor_notify_all(&app->monitor);
    cattr_monitor_unlock(&app->monitor);
}

static BOOL start_composed(HORAPPLIB_APP* app, RESULT* selected) {
    CATALYST_RESULT step = cattr_monitor_create(&app->monitor);
    if (!record_step(selected, &step, HORAPP_GLFW_MONITOR_CREATE)) return FALSE;
    app->monitor_created = TRUE;
    if (app->composition->serialize_native) {
        step = cattr_monitor_create(&app->native_gate);
        if (!record_step(selected, &step, HORAPP_GLFW_NATIVE_GATE_CREATE)) return FALSE;
        app->gate_created = TRUE;
    }

    const HORAPPLIB_COMPOSITION* roles = app->composition;
    step = roles->window.open(roles->window.context, app, &app->window);
    if (!role_step(app, selected, &step, HORAPP_GLFW_WINDOW_CREATE)) return FALSE;
    app->window_opened = TRUE;
    app->frame_window = app->window;
    step = roles->surface.connect(roles->surface.context, app->window, &app->surface);
    if (!role_step(app, selected, &step, HORAPP_GLFW_CONTEXT_ACQUIRE)) return FALSE;
    app->surface_connected = TRUE;

    step = cattr_process_current(&app->process);
    if (!record_step(selected, &step, HORAPP_GLFW_PROCESS_CAPTURE)) return FALSE;
    app->process_captured = TRUE;
    if (app->graphics_dispatcher != 0) {
        THREAD owner;
        step = cattr_thread_current(&owner, &app->process);
        if (!record_step(selected, &step, HORAPP_GRAPHICS_OWNER_CAPTURE)) return FALSE;
        app->graphics_on_owner = cattr_thread_equals(&owner, app->graphics_dispatcher->thread);
        step = cattr_thread_free(&owner);
        if (!record_step(selected, &step, HORAPP_GRAPHICS_OWNER_FREE)) return FALSE;
        if (app->graphics_on_owner) {
            step = cattr_dispatcher_poll(app->graphics_dispatcher);
            if (!record_step(selected, &step, HORAPP_GRAPHICS_INITIAL_POLL)) return FALSE;
        }
    }
    step = cattr_thread_create(&app->render_thread, &app->process, (POINTERX) render_worker, app);
    if (!record_step(selected, &step, HORAPP_GLFW_THREAD_CREATE)) return FALSE;
    app->render_created = TRUE;
    step = cattr_thread_start(&app->render_thread);
    if (!record_step(selected, &step, HORAPP_GLFW_THREAD_START)) return FALSE;
    app->render_started = TRUE;
    return TRUE;
}

static void request_exit_locked(HORAPPLIB_APP* app, INT exit_code) {
    if (!app->exit_requested) {
        app->exit_requested = TRUE;
        app->exit_code = exit_code;
    }
    app->stop = TRUE;
    cattr_monitor_notify_all(&app->monitor);
}

static void app_worker(POINTERW context) {
    HORAPPLIB_APP* app = (HORAPPLIB_APP*) context;
    INT code = app->run(app, app->context);
    cattr_monitor_lock(&app->monitor);
    if (code != 0) request_exit_locked(app, code);
    app->app_finished = TRUE;
    cattr_monitor_notify_all(&app->monitor);
    cattr_monitor_unlock(&app->monitor);
}

static BOOL start_app_worker(HORAPPLIB_APP* app, RESULT* selected) {
    CATALYST_RESULT step = cattr_thread_create(&app->app_thread, &app->process, (POINTERX) app_worker, app);
    if (!record_step(selected, &step, HORAPP_GLFW_QUICK_THREAD_CREATE)) return FALSE;
    app->app_created = TRUE;
    step = cattr_thread_start(&app->app_thread);
    if (!record_step(selected, &step, HORAPP_GLFW_QUICK_THREAD_START)) return FALSE;
    app->app_started = TRUE;
    return TRUE;
}

static void run_owner_request(HORAPPLIB_APP* app) {
    cattr_monitor_lock(&app->monitor);
    RENDER_REQUEST* request = app->stop ? 0 : app->pending_owner;
    if (request != 0) {
        app->pending_owner = 0;
        request->taken = TRUE;
    }
    cattr_monitor_unlock(&app->monitor);
    if (request != 0) run_render_request(app, app, request, 0, 0);
}

static void run_owner(HORAPPLIB_APP* app, RESULT* selected) {
    const HORAPPLIB_WINDOW_ROLE* window = &app->composition->window;
    BOOL shown = FALSE;
    for (;;) {
        BOOL closed = FALSE;
        UINT width = 0, height = 0;
        cattr_monitor_lock(&app->monitor);
        const void* frame_window = app->frame_window;
        cattr_monitor_unlock(&app->monitor);
        native_lock(app);
        CATALYST_RESULT step = window->poll(app->window, &closed, &width, &height);
        native_unlock(app);
        if (!role_step(app, selected, &step, HORAPP_GLFW_WINDOW_PUMP) || closed) return;

        #if defined(HORAPPLIB_GLFW_OPENGL) && HORAPPLIB_GLFW_OPENGL
            if (app->built_in_adapter && frame_window != app->window) {
                width = 0;
                height = 0;
                if (frame_window != 0) {
                    native_lock(app);
                    CRYWNLIB_WINDOW* active = (CRYWNLIB_WINDOW*) frame_window;
                    DISPATCHER* dispatcher = crywn_window_get_dispatcher(active);
                    if (dispatcher != crywn_window_get_dispatcher((CRYWNLIB_WINDOW*) app->window)) {
                        step = cattr_dispatcher_poll(dispatcher);
                        if (!role_step(app, selected, &step, HORAPP_GLFW_WINDOW_PUMP)) {
                            native_unlock(app);
                            return;
                        }
                    }
                    step = crywn_glfw_opengl_get_framebuffer_size(active, &width, &height);
                    native_unlock(app);
                    if (!role_step(app, selected, &step, HORAPP_GLFW_FRAMEBUFFER)) return;
                }
            }
        #endif

        cattr_monitor_lock(&app->monitor);
        BOOL stop = app->stop || app->render_finished ? TRUE : FALSE;
        BOOL presented = app->first_presented;
        BOOL renderer_ready = app->renderer_ready;
        if (!stop && frame_window == app->frame_window && (app->width != width || app->height != height)) {
            app->width = width;
            app->height = height;
            if (app->on_demand) app->frame_requested = TRUE;
            cattr_monitor_notify_all(&app->monitor);
        }
        cattr_monitor_unlock(&app->monitor);
        if (stop) return;

        if (renderer_ready && app->run != 0 && !app->app_started && !start_app_worker(app, selected)) return;

        if (presented && !shown) {
            native_lock(app);
            step = window->show(app->window);
            native_unlock(app);
            if (!role_step(app, selected, &step, HORAPP_GLFW_WINDOW_SHOW)) return;
            shown = TRUE;
            if (app->first_frame != 0) {
                if (!status_code_is_success(step.status)) return;
                cattr_monitor_lock(&app->monitor);
                app->shown = TRUE;
                cattr_monitor_notify_all(&app->monitor);
                cattr_monitor_unlock(&app->monitor);
            }
        }

        if (shown) run_owner_request(app);
        if (app->graphics_on_owner) {
            step = cattr_dispatcher_poll(app->graphics_dispatcher);
            if (!record_step(selected, &step, HORAPP_GRAPHICS_POLL)) return;
        }
        step = window->wait(app->window, 4);
        if (step.status != STATUS_CODE_ERROR_TIMEOUT && !role_step(app, selected, &step, HORAPP_GLFW_OWNER_WAIT)) return;
    }
}

static BOOL render_has_finished(POINTERW context) {
    return ((HORAPPLIB_APP*) context)->render_finished;
}

static BOOL app_has_finished(POINTERW context) {
    return ((HORAPPLIB_APP*) context)->app_finished;
}

static void wait_for_borrowed_callbacks(HORAPPLIB_APP* app, RESULT* selected, BOOL (*predicate)(POINTERW), OPERATION_CODE operation) {
    for (;;) {
        cattr_monitor_lock(&app->monitor);
        CATALYST_RESULT step = cattr_monitor_wait(&app->monitor, CATALYST_NUINT_MAX, predicate, app);
        BOOL finished = predicate(app);
        cattr_monitor_unlock(&app->monitor);
        record_step(selected, &step, operation);
        if (finished) return;
    }
}

static void drain_owner_graphics(HORAPPLIB_APP* app, RESULT* selected) {
    for (;;) {
        cattr_monitor_lock(&app->monitor);
        const BOOL finished = render_has_finished(app);
        cattr_monitor_unlock(&app->monitor);
        if (finished) return;

        RESULT step = cattr_dispatcher_poll(app->graphics_dispatcher);
        record_step(selected, &step, HORAPP_GRAPHICS_DRAIN_POLL);
        if (step.status == STATUS_CODE_SUCCESS) continue;
        cattr_monitor_lock(&app->monitor);
        step = cattr_monitor_wait(&app->monitor, 1, render_has_finished, app);
        cattr_monitor_unlock(&app->monitor);
        if (step.status != STATUS_CODE_ERROR_TIMEOUT) record_step(selected, &step, HORAPP_GRAPHICS_DRAIN_WAIT);
    }
}

static void release_composed(HORAPPLIB_APP* app, RESULT* selected, INT* exit_code) {
    CATALYST_RESULT step;
    BOOL retained = FALSE;
    if (app->render_started) {
        stop_app(app);
        if (app->graphics_on_owner) drain_owner_graphics(app, selected);
    }
    if (app->app_started) {
        step = cattr_thread_wait(&app->app_thread);
        record_step(selected, &step, HORAPP_GLFW_QUICK_THREAD_JOIN);
        if (!status_code_is_success(step.status)) {
            wait_for_borrowed_callbacks(app, selected, app_has_finished, HORAPP_GLFW_QUICK_FINISHED_WAIT);
            retained = TRUE;
        }
    }
    if (app->app_created && !retained) {
        step = cattr_thread_free(&app->app_thread);
        if (!record_step(selected, &step, HORAPP_GLFW_QUICK_THREAD_FREE)) retained = TRUE;
    }
    if (app->render_started) {
        step = cattr_thread_wait(&app->render_thread);
        record_step(selected, &step, HORAPP_GLFW_THREAD_JOIN);
        if (!status_code_is_success(step.status)) {
            wait_for_borrowed_callbacks(app, selected, render_has_finished, HORAPP_GLFW_WORKER_FINISHED_WAIT);
            *exit_code = app->exit_code;
            return;
        }
        record_step(selected, &app->render_result, app->render_result.operation);
    }
    *exit_code = app->exit_code;
    if (app->render_created) {
        step = cattr_thread_free(&app->render_thread);
        if (!record_step(selected, &step, HORAPP_GLFW_THREAD_FREE)) retained = TRUE;
    }
    if (app->process_captured && !retained) {
        step = cattr_process_free(&app->process);
        if (!record_step(selected, &step, HORAPP_GLFW_PROCESS_FREE)) retained = TRUE;
    }
    if (app->surface_detach_failed) return;
    const HORAPPLIB_COMPOSITION* roles = app->composition;
    if (app->surface_connected) {
        step = roles->surface.disconnect(roles->surface.context, app->window, app->surface);
        if (!role_step(app, selected, &step, HORAPP_GLFW_CONTEXT_RELEASE)) return;
    }
    if (app->window_opened) {
        step = roles->window.close(roles->window.context, app->window);
        if (!role_step(app, selected, &step, HORAPP_GLFW_WINDOW_FREE)) return;
    }
    if (app->gate_created) {
        step = cattr_monitor_free(&app->native_gate);
        if (!record_step(selected, &step, HORAPP_GLFW_NATIVE_GATE_FREE)) retained = TRUE;
    }
    if (app->monitor_created) {
        step = cattr_monitor_free(&app->monitor);
        if (!record_step(selected, &step, HORAPP_GLFW_MONITOR_FREE)) retained = TRUE;
    }
    if (!retained) {
        step = catmm_free(app);
        record_step(selected, &step, HORAPP_GLFW_FREE);
    }
}

static CATALYST_RESULT run_composed(const HORAPPLIB_COMPOSITION* composition, DISPATCHER* graphics_dispatcher, HORAPPLIB_APP_RUN run, HORAPPLIB_APP_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code, CONTEXT_CODE method, BOOL built_in_adapter, BOOL on_demand) {
    *exit_code = 0;
    RESULT selected(STATUS_CODE_SUCCESS, method, 0, 0);
    POINTERW memory;
    CATALYST_RESULT step = catmm_alloc(&memory, (NUINT) sizeof(HORAPPLIB_APP));
    if (!record_step(&selected, &step, HORAPP_GLFW_ALLOCATE)) return selected;
    HORAPPLIB_APP* app = (HORAPPLIB_APP*) memory;
    HORAPPLIB_APP initialized = HORAPPLIB_APP();
    *app = initialized;
    app->composition = composition;
    app->graphics_dispatcher = graphics_dispatcher;
    app->run = run;
    app->first_frame = first_frame;
    app->context = context;
    app->built_in_adapter = built_in_adapter;
    app->on_demand = on_demand;
    if (start_composed(app, &selected)) run_owner(app, &selected);
    release_composed(app, &selected, exit_code);
    return selected;
}

CATALYST_RESULT horapp_run_composed(const HORAPPLIB_COMPOSITION* composition, HORAPPLIB_APP_RUN run, HORAPPLIB_APP_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code) {
    return run_composed(composition, 0, run, first_frame, context, exit_code, HORAPP_CONTEXT_COMPOSED, FALSE, FALSE);
}

CATALYST_RESULT horapp_run_composed_with_dispatcher(const HORAPPLIB_COMPOSITION* composition, struct CATTRLIB_DISPATCHER* graphics_dispatcher, HORAPPLIB_APP_RUN run, HORAPPLIB_APP_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code) {
    return run_composed(composition, graphics_dispatcher, run, first_frame, context, exit_code, HORAPP_CONTEXT_COMPOSED_DISPATCHER, FALSE, FALSE);
}

struct RENDER_WAIT {
    HORAPPLIB_APP* app;
    RENDER_REQUEST* request;
};

static BOOL render_command_done(POINTERW context) {
    const RENDER_WAIT* wait = (const RENDER_WAIT*) context;
    return wait->request->completed ||
        (!wait->request->taken && (wait->app->stop || wait->app->render_finished)) ? TRUE : FALSE;
}

static CATALYST_RESULT run_app_command(HORAPPLIB_APP* app, HORAPPLIB_RENDER_COMMAND command, void* context, BOOL owner) {
    RENDER_REQUEST request = RENDER_REQUEST();
    request.run = command;
    request.context = context;
    RENDER_WAIT wait = { app, &request };
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_RENDER_COMMAND, 0, 0);

    cattr_monitor_lock(&app->monitor);
    if (!app->renderer_ready || app->stop || app->render_finished) {
        cattr_monitor_unlock(&app->monitor);
        return RESULT(STATUS_CODE_ERROR_INVALID_STATE, HORAPP_CONTEXT_RENDER_COMMAND, HORAPP_COMMAND_UNAVAILABLE, 0);
    }
    RENDER_REQUEST** pending = owner ? &app->pending_owner : &app->pending;
    *pending = &request;
    cattr_monitor_notify_all(&app->monitor);
    while (!render_command_done(&wait)) {
        const CATALYST_RESULT step = cattr_monitor_wait(&app->monitor, CATALYST_NUINT_MAX, render_command_done, &wait);
        if (!record_step(&selected, &step, HORAPP_COMMAND_WAIT_ERROR)) {
            if (!request.taken) {
                *pending = 0;
                cattr_monitor_unlock(&app->monitor);
                return selected;
            }
            /* A taken callback still borrows this request and must be able to publish completion. */
            cattr_monitor_unlock(&app->monitor);
            cattr_monitor_lock(&app->monitor);
        }
    }
    if (!request.taken) {
        *pending = 0;
        cattr_monitor_unlock(&app->monitor);
        return RESULT(STATUS_CODE_ERROR_INTERRUPTED, HORAPP_CONTEXT_RENDER_COMMAND, HORAPP_COMMAND_CANCELLED, 0);
    }
    cattr_monitor_unlock(&app->monitor);

    if (!status_code_is_success(selected.status)) return selected;
    return RESULT(request.result.status, HORAPP_CONTEXT_RENDER_COMMAND, HORAPP_COMMAND_COMPLETE, request.result.detail);
}

CATALYST_RESULT horapp_app_run_renderer_command(HORAPPLIB_APP* app, HORAPPLIB_RENDER_COMMAND command, void* context) {
    return run_app_command(app, command, context, FALSE);
}

void horapp_app_get_framebuffer_size(HORAPPLIB_APP* app, CATALYST_UINT* width, CATALYST_UINT* height) {
    cattr_monitor_lock(&app->monitor);
    *width = app->width;
    *height = app->height;
    cattr_monitor_unlock(&app->monitor);
}

CATALYST_BOOL horapp_app_is_closing(HORAPPLIB_APP* app) {
    cattr_monitor_lock(&app->monitor);
    BOOL closing = app->stop || app->render_finished ? TRUE : FALSE;
    cattr_monitor_unlock(&app->monitor);
    return closing;
}

void horapp_app_request_exit(HORAPPLIB_APP* app, CATALYST_INT exit_code) {
    cattr_monitor_lock(&app->monitor);
    request_exit_locked(app, exit_code);
    cattr_monitor_unlock(&app->monitor);
}

#endif

#if defined(HORAPPLIB_GLFW_OPENGL) && HORAPPLIB_GLFW_OPENGL

struct GLFW_TARGET {
    HORAPPLIB_GLFW_OPENGL_ADAPTER* adapter;
    CRYWNLIB_WINDOW* window;
    CRYWNLIB_GLFW_OPENGL_CONTEXT* surface;
};

struct HORAPPLIB_GLFW_OPENGL_ADAPTER {
    const HORAPPLIB_GLFW_OPENGL_OPTIONS* options;
    const LUMGLLIB_LAYER* startup_layers;
    NUINT startup_count;
    NUINT layer_capacity;
    LUMGLLIB_LAYER_ERROR diagnostics;
    POINTERW diagnostic_context;
    HORAPPLIB_GLFW_QUICK_RUN run;
    HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame;
    POINTERW context;
    HORAPPLIB_APP* app;
    LUMGLLIB_RENDERER renderer;
    GLFW_TARGET primary;
    GLFW_TARGET alternate[2];
    GLFW_TARGET* active;
    LUMGLLIB_LAYER* slots;
    UINT width;
    UINT height;
    BOOL presented;
};

typedef HORAPPLIB_GLFW_OPENGL_ADAPTER GLFW_OPENGL_ADAPTER;

static CATALYST_RESULT glfw_result(OPERATION_CODE operation) {
    return RESULT(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, operation, 0);
}

static CATALYST_RESULT glfw_result(CATALYST_RESULT result, OPERATION_CODE operation) {
    return RESULT(result.status, HORAPP_CONTEXT_GLFW_OPENGL_RUN, operation, result.detail);
}

static void glfw_request_close(POINTERW context, POINTERW arguments) {
    window::WINDOW_CLOSING_ARGS* close = (window::WINDOW_CLOSING_ARGS*) arguments;
    /* The render worker still borrows the drawable until it detaches and is joined. */
    close->cancel = TRUE;
    stop_app((HORAPPLIB_APP*) context);
}

static CATALYST_RESULT glfw_open(void* context, HORAPPLIB_APP* app, void** output) {
    GLFW_OPENGL_ADAPTER* adapter = (GLFW_OPENGL_ADAPTER*) context;
    adapter->app = app;
    const HORAPPLIB_GLFW_OPENGL_OPTIONS* requested = adapter->options;
    app->red = requested->red;
    app->green = requested->green;
    app->blue = requested->blue;
    app->alpha = requested->alpha;

    CRYWNLIB_WINDOW_OPTIONS options;
    crywn_window_options_init(&options);
    if (requested->title != 0) options.title = requested->title;
    options.width = requested->width;
    options.height = requested->height;
    options.hidden = TRUE;
    window::WINDOW* window;
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, 0, 0);
    CATALYST_RESULT step = crywn_window_init(&window, &options);
    if (!record_step(&selected, &step, HORAPP_GLFW_WINDOW_INIT)) return selected;
    step = crywn_glfw_window_create_opengl(window);
    if (record_step(&selected, &step, HORAPP_GLFW_WINDOW_CREATE)) {
        step = crywn_window_subscribe(window, CRYWNLIB_WINDOW_EVENT_CLOSING, (POINTERX) glfw_request_close, app);
        if (record_step(&selected, &step, HORAPP_GLFW_CLOSE_SUBSCRIBE)) {
            *output = window;
            return selected;
        }
    }
    step = crywn_window_free(window);
    record_step(&selected, &step, HORAPP_GLFW_WINDOW_FREE);
    return selected;
}

static CATALYST_RESULT glfw_poll(void* instance, BOOL* closed, UINT* width, UINT* height) {
    window::WINDOW* window = (window::WINDOW*) instance;
    CATALYST_RESULT step = crywn_glfw_opengl_pump(window);
    if (!status_code_is_success(step.status) && !status_code_is_warning(step.status)) return glfw_result(step, HORAPP_GLFW_WINDOW_PUMP);
    *closed = crywn_window_is_closed(window);
    if (*closed) return glfw_result(step, HORAPP_GLFW_WINDOW_PUMP);
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, 0, 0);
    record_step(&selected, &step, HORAPP_GLFW_WINDOW_PUMP);
    step = crywn_glfw_opengl_get_framebuffer_size(window, width, height);
    record_step(&selected, &step, HORAPP_GLFW_FRAMEBUFFER);
    return selected;
}

static CATALYST_RESULT glfw_show(void* window) {
    return glfw_result(crywn_window_show((window::WINDOW*) window), HORAPP_GLFW_WINDOW_SHOW);
}

static CATALYST_RESULT glfw_wait(void* window, NUINT milliseconds) {
    return glfw_result(cattr_dispatcher_wait(crywn_window_get_dispatcher((window::WINDOW*) window), milliseconds), HORAPP_GLFW_OWNER_WAIT);
}

static CATALYST_RESULT glfw_release_target(GLFW_TARGET* target) {
    if (target->surface == 0) return glfw_result(HORAPP_GLFW_CONTEXT_RELEASE);
    const CATALYST_RESULT step = crywn_glfw_opengl_context_release(target->window, target->surface);
    if (status_code_is_success(step.status)) {
        target->surface = 0;
        target->window = 0;
    }
    return glfw_result(step, HORAPP_GLFW_CONTEXT_RELEASE);
}

static CATALYST_RESULT glfw_close(void* context, void* instance) {
    GLFW_OPENGL_ADAPTER* adapter = (GLFW_OPENGL_ADAPTER*) context;
    window::WINDOW* window = (window::WINDOW*) instance;
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, 0, 0);
    CATALYST_RESULT step = glfw_release_target(&adapter->alternate[0]);
    record_step(&selected, &step, HORAPP_GLFW_CONTEXT_RELEASE);
    step = glfw_release_target(&adapter->alternate[1]);
    record_step(&selected, &step, HORAPP_GLFW_CONTEXT_RELEASE);
    step = crywn_window_unsubscribe(window, CRYWNLIB_WINDOW_EVENT_CLOSING, (POINTERX) glfw_request_close, adapter->app);
    record_step(&selected, &step, HORAPP_GLFW_CLOSE_UNSUBSCRIBE);
    step = crywn_window_free(window);
    record_step(&selected, &step, HORAPP_GLFW_WINDOW_FREE);
    return selected;
}

static CATALYST_RESULT glfw_connect(void*, void* window, void** output) {
    CRYWNLIB_GLFW_OPENGL_CONTEXT* surface;
    const CATALYST_RESULT step = crywn_glfw_opengl_context_acquire((window::WINDOW*) window, &surface);
    if (status_code_is_success(step.status) || status_code_is_warning(step.status)) *output = surface;
    return glfw_result(step, HORAPP_GLFW_CONTEXT_ACQUIRE);
}

static CATALYST_RESULT glfw_bind(void* surface) {
    return glfw_result(crywn_glfw_opengl_context_bind((CRYWNLIB_GLFW_OPENGL_CONTEXT*) surface), HORAPP_GLFW_CONTEXT_BIND);
}

static CATALYST_RESULT glfw_unbind(void* surface) {
    return glfw_result(crywn_glfw_opengl_context_detach((CRYWNLIB_GLFW_OPENGL_CONTEXT*) surface), HORAPP_GLFW_CONTEXT_DETACH);
}

static CATALYST_RESULT glfw_disconnect(void*, void* window, void* surface) {
    return glfw_result(crywn_glfw_opengl_context_release((window::WINDOW*) window, (CRYWNLIB_GLFW_OPENGL_CONTEXT*) surface), HORAPP_GLFW_CONTEXT_RELEASE);
}

static CATALYST_RESULT glfw_lumen_current(void*) {
    /* Horizon binds the exclusive loan once for the worker's whole renderer lifetime. */
    return glfw_result(HORAPP_GLFW_CONTEXT_BIND);
}

static CATALYST_RESULT glfw_lumen_size(void* context, UINT* width, UINT* height) {
    GLFW_OPENGL_ADAPTER* adapter = ((GLFW_TARGET*) context)->adapter;
    *width = adapter->width;
    *height = adapter->height;
    return glfw_result(HORAPP_GLFW_FRAMEBUFFER);
}

static CATALYST_RESULT glfw_lumen_present(void* context) {
    GLFW_TARGET* target = (GLFW_TARGET*) context;
    const CATALYST_RESULT step = crywn_glfw_opengl_context_present(target->surface);
    target->adapter->presented = step.status == STATUS_CODE_SUCCESS ? TRUE : FALSE;
    return step;
}

static CATALYST_RESULT glfw_lumen_vsync(void* context, BOOL enabled) {
    return crywn_glfw_opengl_context_set_vsync(((GLFW_TARGET*) context)->surface, enabled);
}

static CATALYST_RESULT glfw_lumen_time(void*, ULONG* ticks, ULONG* frequency) {
    return crywn_glfw_opengl_get_time(ticks, frequency);
}

static LUMGLLIB_SURFACE glfw_lumen_surface(GLFW_TARGET* target) {
    const LUMGLLIB_SURFACE surface = { target, glfw_lumen_current, glfw_lumen_size, glfw_lumen_present, glfw_lumen_vsync, glfw_lumen_time };
    return surface;
}

static CATALYST_RESULT glfw_renderer_stop(void* renderer) {
    GLFW_OPENGL_ADAPTER* adapter = (GLFW_OPENGL_ADAPTER*) renderer;
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, 0, 0);
    for (BYTE index = 0; index < (BYTE) 2; ++index) {
        if (adapter->alternate[index].surface != 0) {
            const CATALYST_RESULT step = glfw_unbind(adapter->alternate[index].surface);
            record_step(&selected, &step, HORAPP_GLFW_CONTEXT_DETACH);
        }
    }
    while (adapter->renderer.layer_count != 0) {
        const NUINT index = (NUINT) (adapter->renderer.layer_count - (NUINT) 1);
        const LUMGLLIB_LAYER layer = adapter->slots[index];
        if (!lumgl_renderer_unregister_layer(&adapter->renderer, &layer)) {
            CATALYST_RESULT step = RESULT(STATUS_CODE_FATAL_INVARIANT_VIOLATION, HORAPP_CONTEXT_GLFW_OPENGL_RUN, HORAPP_GLFW_LAYER_UNREGISTER, 0);
            record_step(&selected, &step, HORAPP_GLFW_LAYER_UNREGISTER);
            break;
        }
    }
    if (adapter->slots != 0) {
        const CATALYST_RESULT step = catmm_free(adapter->slots);
        record_step(&selected, &step, HORAPP_GLFW_LAYER_FREE);
    }
    return selected;
}

static CATALYST_RESULT glfw_renderer_start(void* context, void* instance, HORAPPLIB_APP* app, void** output) {
    GLFW_OPENGL_ADAPTER* adapter = (GLFW_OPENGL_ADAPTER*) context;
    adapter->app = app;
    adapter->slots = 0;
    adapter->primary.adapter = adapter;
    adapter->primary.window = (CRYWNLIB_WINDOW*) app->window;
    adapter->primary.surface = (CRYWNLIB_GLFW_OPENGL_CONTEXT*) instance;
    adapter->active = &adapter->primary;
    LUMGLLIB_SURFACE surface = glfw_lumen_surface(&adapter->primary);
    LUMGLLIB_CALLBACKS callbacks = LUMGLLIB_CALLBACKS();
    lumgl_renderer_init(&adapter->renderer, &surface, &callbacks);

    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_OPENGL_RUN, 0, 0);
    CATALYST_RESULT step = lumgl_renderer_set_vsync(&adapter->renderer, adapter->options->vsync);
    if (!record_step(&selected, &step, HORAPP_GLFW_VSYNC)) return selected;
    step = lumgl_renderer_set_target_fps(&adapter->renderer, adapter->options->target_fps);
    if (!record_step(&selected, &step, HORAPP_GLFW_FRAME_RATE)) return selected;
    if (adapter->layer_capacity != 0) {
        POINTERW slots;
        step = catmm_alloc(&slots, adapter->layer_capacity * (NUINT) sizeof(LUMGLLIB_LAYER));
        if (!record_step(&selected, &step, HORAPP_GLFW_LAYER_ALLOCATE)) return selected;
        adapter->slots = (LUMGLLIB_LAYER*) slots;
        lumgl_renderer_reserve_layers(&adapter->renderer, adapter->slots, adapter->layer_capacity, adapter->diagnostics, adapter->diagnostic_context);
        for (NUINT index = 0; index < adapter->startup_count; ++index) {
            step = lumgl_renderer_register_layer(&adapter->renderer, &adapter->startup_layers[index]);
            if (!record_step(&selected, &step, HORAPP_GLFW_LAYER_REGISTER)) {
                step = glfw_renderer_stop(adapter);
                role_step(adapter->app, &selected, &step, HORAPP_RENDERER_STOP);
                return selected;
            }
        }
    }
    *output = adapter;
    return selected;
}

static NUINT glfw_renderer_wait(const LUMGLLIB_RENDERER* renderer) {
    const ULONG maximum = 4;
    if (renderer->wait_ticks == 0) return (NUINT) maximum;
    const ULONG frequency = renderer->tick_frequency;
    const ULONG ticks_per_millisecond = frequency / (ULONG) 1000 + (frequency % (ULONG) 1000 != 0 ? (ULONG) 1 : (ULONG) 0);
    if (ticks_per_millisecond == 0) return 1;
    const ULONG milliseconds = renderer->wait_ticks / ticks_per_millisecond;
    if (milliseconds > maximum) return (NUINT) maximum;
    return milliseconds != 0 ? (NUINT) milliseconds : 1;
}

static LUMRDLIB_PIXEL glfw_render_color(HORAPPLIB_APP* app) {
    cattr_monitor_lock(&app->monitor);
    const LUMRDLIB_PIXEL color = { app->red, app->green, app->blue, app->alpha };
    cattr_monitor_unlock(&app->monitor);
    return color;
}

static void glfw_set_frame_size(GLFW_OPENGL_ADAPTER* adapter, UINT width, UINT height) {
    adapter->width = width;
    adapter->height = height;
    adapter->presented = FALSE;
}

static CATALYST_RESULT glfw_frame(void* renderer, UINT width, UINT height, BOOL* presented, NUINT* wait_milliseconds) {
    GLFW_OPENGL_ADAPTER* adapter = (GLFW_OPENGL_ADAPTER*) renderer;
    glfw_set_frame_size(adapter, width, height);
    const LUMRDLIB_PIXEL color = glfw_render_color(adapter->app);
    const CATALYST_RESULT step = adapter->app->on_demand ? lumgl_renderer_render(&adapter->renderer, color) : lumgl_renderer_step(&adapter->renderer, color);
    *presented = adapter->presented;
    *wait_milliseconds = !adapter->app->on_demand && step.status == STATUS_CODE_SUCCESS_NOOP ? glfw_renderer_wait(&adapter->renderer) : 0;
    return glfw_result(step, HORAPP_GLFW_FRAME);
}

static INT glfw_run_callback(HORAPPLIB_APP* app, void* context) {
    GLFW_OPENGL_ADAPTER* adapter = (GLFW_OPENGL_ADAPTER*) context;
    return adapter->run((HORAPPLIB_GLFW_QUICK_APP*) app, adapter->context);
}

static void glfw_first_frame_callback(HORAPPLIB_APP* app, void* context) {
    GLFW_OPENGL_ADAPTER* adapter = (GLFW_OPENGL_ADAPTER*) context;
    adapter->first_frame((HORAPPLIB_GLFW_QUICK_APP*) app, adapter->context);
}

static HORAPPLIB_COMPOSITION glfw_roles(GLFW_OPENGL_ADAPTER* adapter) {
    const HORAPPLIB_COMPOSITION roles = {
        { adapter, glfw_open, glfw_poll, glfw_show, glfw_wait, glfw_close },
        { 0, glfw_connect, glfw_bind, glfw_unbind, glfw_disconnect },
        { adapter, glfw_renderer_start, glfw_frame, glfw_renderer_stop },
#if defined(HORAPPLIB_SERIALIZE_GLFW_CONTEXT)
        TRUE
#else
        FALSE
#endif
    };
    return roles;
}

CATALYST_RESULT horapp_glfw_opengl_adapter_create(HORAPPLIB_GLFW_OPENGL_ADAPTER** adapter, HORAPPLIB_COMPOSITION* composition, const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, const LUMGLLIB_LAYER* layers, CATALYST_NUINT count, LUMGLLIB_LAYER_ERROR diagnostics, void* diagnostic_context) {
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_ADAPTER_CREATE, 0, 0);
    if (count > CATALYST_NUINT_MAX / (NUINT) sizeof(LUMGLLIB_LAYER)) return RESULT(STATUS_CODE_ERROR_BUFFER_OVERFLOW, HORAPP_CONTEXT_GLFW_ADAPTER_CREATE, HORAPP_GLFW_ADAPTER_CAPACITY, 0);
    POINTERW memory;
    CATALYST_RESULT step = catmm_alloc(&memory, (NUINT) sizeof(GLFW_OPENGL_ADAPTER));
    if (!record_step(&selected, &step, HORAPP_GLFW_ADAPTER_ALLOCATE)) return selected;

    GLFW_OPENGL_ADAPTER initialized = GLFW_OPENGL_ADAPTER();
    GLFW_OPENGL_ADAPTER* native = (GLFW_OPENGL_ADAPTER*) memory;
    *native = initialized;
    native->options = options;
    native->startup_layers = layers;
    native->startup_count = count;
    native->layer_capacity = count;
    native->diagnostics = diagnostics;
    native->diagnostic_context = diagnostic_context;
    *composition = glfw_roles(native);
    *adapter = native;
    return selected;
}

CATALYST_RESULT horapp_glfw_opengl_adapter_free(HORAPPLIB_GLFW_OPENGL_ADAPTER* adapter) {
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_ADAPTER_FREE, 0, 0);
    const CATALYST_RESULT step = catmm_free(adapter);
    record_step(&selected, &step, HORAPP_GLFW_ADAPTER_RELEASE);
    return selected;
}

static CATALYST_RESULT glfw_opengl_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, const LUMGLLIB_LAYER* layers, NUINT count, NUINT layer_capacity, LUMGLLIB_LAYER_ERROR diagnostics, POINTERW diagnostic_context, HORAPPLIB_GLFW_QUICK_RUN quick_run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, POINTERW context, INT* exit_code, CONTEXT_CODE method, BOOL on_demand) {
    *exit_code = 0;
    if (layer_capacity > CATALYST_NUINT_MAX / (NUINT) sizeof(LUMGLLIB_LAYER)) return RESULT(STATUS_CODE_ERROR_BUFFER_OVERFLOW, method, HORAPP_GLFW_LAYER_CAPACITY, 0);
    GLFW_OPENGL_ADAPTER adapter = GLFW_OPENGL_ADAPTER();
    adapter.options = options;
    adapter.startup_layers = layers;
    adapter.startup_count = count;
    adapter.layer_capacity = layer_capacity;
    adapter.diagnostics = diagnostics;
    adapter.diagnostic_context = diagnostic_context;
    adapter.run = quick_run;
    adapter.first_frame = first_frame;
    adapter.context = context;

    HORAPPLIB_COMPOSITION roles = glfw_roles(&adapter);
    if (quick_run != 0) roles.serialize_native = TRUE;
    return run_composed(&roles, 0, quick_run != 0 ? glfw_run_callback : 0, first_frame != 0 ? glfw_first_frame_callback : 0, &adapter, exit_code, method, TRUE, on_demand);
}

CATALYST_RESULT horapp_glfw_opengl_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options) {
    INT exit_code;
    return glfw_opengl_run(options, 0, 0, 0, 0, 0, 0, 0, 0, &exit_code, HORAPP_CONTEXT_GLFW_OPENGL_RUN, FALSE);
}

CATALYST_RESULT horapp_glfw_opengl_run_with_layers(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, const LUMGLLIB_LAYER* layers, CATALYST_NUINT count, LUMGLLIB_LAYER_ERROR diagnostics, void* diagnostic_context) {
    INT exit_code;
    return glfw_opengl_run(options, layers, count, count, diagnostics, diagnostic_context, 0, 0, 0, &exit_code, HORAPP_CONTEXT_GLFW_OPENGL_RUN_WITH_LAYERS, FALSE);
}

CATALYST_RESULT horapp_glfw_opengl_quick_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, HORAPPLIB_GLFW_QUICK_RUN run, void* context, CATALYST_INT* exit_code) {
    return horapp_glfw_opengl_quick_run_with_first_frame(options, run, 0, context, exit_code);
}

CATALYST_RESULT horapp_glfw_opengl_quick_run_with_first_frame(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, HORAPPLIB_GLFW_QUICK_RUN run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code) {
    return glfw_opengl_run(options, 0, 0, 0, 0, 0, run, first_frame, context, exit_code, HORAPP_CONTEXT_GLFW_OPENGL_QUICK_RUN, FALSE);
}

CATALYST_RESULT horapp_glfw_opengl_quick_run_with_renderer_controls(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, CATALYST_NUINT layer_capacity, HORAPPLIB_GLFW_QUICK_RUN run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code) {
    return glfw_opengl_run(options, 0, 0, layer_capacity, 0, 0, run, first_frame, context, exit_code, HORAPP_CONTEXT_GLFW_QUICK_RENDER_CONTROLS, FALSE);
}

CATALYST_RESULT horapp_glfw_opengl_quick_run_on_demand(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, CATALYST_NUINT layer_capacity, HORAPPLIB_GLFW_QUICK_RUN run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code) {
    return glfw_opengl_run(options, 0, 0, layer_capacity, 0, 0, run, first_frame, context, exit_code, HORAPP_CONTEXT_GLFW_QUICK_ON_DEMAND, TRUE);
}

static CATALYST_RESULT glfw_register_command(void* renderer, void* context, UINT, UINT, BOOL*) {
    return lumgl_renderer_register_layer(&((GLFW_OPENGL_ADAPTER*) renderer)->renderer, (const LUMGLLIB_LAYER*) context);
}

struct GLFW_REMOVE_LAYER {
    const LUMGLLIB_LAYER* layer;
    BOOL* removed;
};

static CATALYST_RESULT glfw_unregister_command(void* renderer, void* context, UINT, UINT, BOOL*) {
    GLFW_REMOVE_LAYER* request = (GLFW_REMOVE_LAYER*) context;
    *request->removed = lumgl_renderer_unregister_layer(&((GLFW_OPENGL_ADAPTER*) renderer)->renderer, request->layer);
    return RESULT(*request->removed ? STATUS_CODE_SUCCESS : STATUS_CODE_SUCCESS_NOOP, HORAPP_CONTEXT_GLFW_LAYER_UNREGISTER, 0, 0);
}

static CATALYST_RESULT glfw_render_command(void* renderer, void*, UINT width, UINT height, BOOL* presented) {
    GLFW_OPENGL_ADAPTER* adapter = (GLFW_OPENGL_ADAPTER*) renderer;
    glfw_set_frame_size(adapter, width, height);
    const CATALYST_RESULT step = lumgl_renderer_render(&adapter->renderer, glfw_render_color(adapter->app));
    *presented = adapter->presented;
    return step;
}

struct GLFW_CLEAR_NOW {
    LUMRDLIB_PIXEL color;
    BOOL depth;
};

static CATALYST_RESULT glfw_clear_command(void* renderer, void* context, UINT width, UINT height, BOOL* presented) {
    GLFW_OPENGL_ADAPTER* adapter = (GLFW_OPENGL_ADAPTER*) renderer;
    const GLFW_CLEAR_NOW* request = (const GLFW_CLEAR_NOW*) context;
    glfw_set_frame_size(adapter, width, height);
    const CATALYST_RESULT step = lumgl_renderer_clear(&adapter->renderer, request->color, request->depth);
    *presented = adapter->presented;
    return step;
}

static CATALYST_RESULT glfw_forward_command(HORAPPLIB_GLFW_QUICK_APP* app, HORAPPLIB_RENDER_COMMAND run, void* context, CONTEXT_CODE method) {
    const CATALYST_RESULT step = horapp_app_run_renderer_command((HORAPPLIB_APP*) app, run, context);
    return RESULT(step.status, method, step.operation, step.detail);
}

CATALYST_RESULT horapp_glfw_quick_register_layer(HORAPPLIB_GLFW_QUICK_APP* app, const LUMGLLIB_LAYER* layer) {
    LUMGLLIB_LAYER borrowed = *layer;
    return glfw_forward_command(app, glfw_register_command, &borrowed, HORAPP_CONTEXT_GLFW_LAYER_REGISTER);
}

CATALYST_RESULT horapp_glfw_quick_unregister_layer(HORAPPLIB_GLFW_QUICK_APP* app, const LUMGLLIB_LAYER* layer, CATALYST_BOOL* removed) {
    *removed = FALSE;
    GLFW_REMOVE_LAYER request = { layer, removed };
    return glfw_forward_command(app, glfw_unregister_command, &request, HORAPP_CONTEXT_GLFW_LAYER_UNREGISTER);
}

CATALYST_RESULT horapp_glfw_quick_render(HORAPPLIB_GLFW_QUICK_APP* app) {
    return glfw_forward_command(app, glfw_render_command, 0, HORAPP_CONTEXT_GLFW_RENDER_NOW);
}

CATALYST_RESULT horapp_glfw_quick_clear(HORAPPLIB_GLFW_QUICK_APP* app, LUMRDLIB_PIXEL color, CATALYST_BOOL depth) {
    GLFW_CLEAR_NOW request = { color, depth };
    return glfw_forward_command(app, glfw_clear_command, &request, HORAPP_CONTEXT_GLFW_CLEAR_NOW);
}

struct GLFW_TARGET_CHANGE {
    const CRYWNLIB_WINDOW* window;
    GLFW_TARGET* candidate;
    GLFW_TARGET* retired;
    UINT width;
    UINT height;
};

static CATALYST_RESULT glfw_target_result(STATUS_CODE status, OPERATION_CODE operation, BYTE detail = 0) {
    return RESULT(status, HORAPP_CONTEXT_GLFW_TARGET, operation, detail);
}

static CATALYST_RESULT glfw_prepare_target(void* instance, void* context, UINT, UINT, BOOL*) {
    HORAPPLIB_APP* app = (HORAPPLIB_APP*) instance;
    GLFW_OPENGL_ADAPTER* adapter = (GLFW_OPENGL_ADAPTER*) app->context;
    GLFW_TARGET_CHANGE* change = (GLFW_TARGET_CHANGE*) context;
    if (change->window == 0) return glfw_target_result(STATUS_CODE_SUCCESS, HORAPP_TARGET_PREPARE);
    CATALYST_RESULT step = crywn_glfw_opengl_get_framebuffer_size((CRYWNLIB_WINDOW*) change->window, &change->width, &change->height);
    if (!status_code_is_success(step.status)) return glfw_target_result(step.status, HORAPP_TARGET_MEASURE, step.detail);
    if (change->window == adapter->primary.window) {
        change->candidate = &adapter->primary;
        return glfw_target_result(STATUS_CODE_SUCCESS, HORAPP_TARGET_PREPARE);
    }
    GLFW_TARGET* candidate = adapter->alternate[0].surface == 0 ? &adapter->alternate[0] : &adapter->alternate[1];
    if (candidate->surface != 0) return glfw_target_result(STATUS_CODE_FATAL_INVARIANT_VIOLATION, HORAPP_TARGET_SLOT);
    CRYWNLIB_WINDOW* window = (CRYWNLIB_WINDOW*) change->window;
    step = crywn_glfw_opengl_context_acquire(window, &candidate->surface);
    if (!status_code_is_success(step.status)) return glfw_target_result(step.status, HORAPP_TARGET_ACQUIRE, step.detail);
    candidate->adapter = adapter;
    candidate->window = window;
    change->candidate = candidate;
    return glfw_target_result(STATUS_CODE_SUCCESS, HORAPP_TARGET_PREPARE);
}

static CATALYST_RESULT glfw_retire_target(void*, void* context, UINT, UINT, BOOL*) {
    return glfw_release_target((GLFW_TARGET*) context);
}

static CATALYST_RESULT glfw_swap_target(void* renderer, void* context, UINT, UINT, BOOL*) {
    GLFW_OPENGL_ADAPTER* adapter = (GLFW_OPENGL_ADAPTER*) renderer;
    GLFW_TARGET_CHANGE* change = (GLFW_TARGET_CHANGE*) context;
    GLFW_TARGET* previous = adapter->active;
    GLFW_TARGET* candidate = change->candidate;
    if (previous != 0) {
        const CATALYST_RESULT step = glfw_unbind(previous->surface);
        if (!status_code_is_success(step.status)) {
            stop_app(adapter->app);
            return glfw_target_result(step.status, HORAPP_TARGET_DETACH, step.detail);
        }
    }

    CATALYST_RESULT step = glfw_target_result(STATUS_CODE_SUCCESS, HORAPP_TARGET_SWAP);
    if (candidate != 0) {
        step = glfw_bind(candidate->surface);
        step = glfw_target_result(step.status, HORAPP_TARGET_BIND, step.detail);
        if (status_code_is_success(step.status)) {
            const LUMGLLIB_SURFACE surface = glfw_lumen_surface(candidate);
            step = lumgl_renderer_set_surface(&adapter->renderer, &surface);
            step = glfw_target_result(step.status, HORAPP_TARGET_INSTALL, step.detail);
        }
    } else {
        step = lumgl_renderer_set_surface(&adapter->renderer, 0);
        step = glfw_target_result(step.status, HORAPP_TARGET_INSTALL, step.detail);
    }

    if (!status_code_is_success(step.status)) {
        if (candidate != 0) {
            const CATALYST_RESULT detached = glfw_unbind(candidate->surface);
            if (!status_code_is_success(detached.status)) {
                stop_app(adapter->app);
                return glfw_target_result(STATUS_CODE_FATAL_INVARIANT_VIOLATION, HORAPP_TARGET_ROLLBACK, detached.detail);
            }
        }
        if (previous != 0) {
            const CATALYST_RESULT restored = glfw_bind(previous->surface);
            if (!status_code_is_success(restored.status)) {
                stop_app(adapter->app);
                return glfw_target_result(STATUS_CODE_FATAL_INVARIANT_VIOLATION, HORAPP_TARGET_ROLLBACK, restored.detail);
            }
        }
        return step;
    }

    adapter->active = candidate;
    change->retired = previous != &adapter->primary ? previous : 0;
    glfw_set_frame_size(adapter, change->width, change->height);
    cattr_monitor_lock(&adapter->app->monitor);
    adapter->app->frame_window = change->window;
    if (adapter->app->on_demand) adapter->app->frame_requested = change->window != 0 ? TRUE : FALSE;
    adapter->app->width = change->width;
    adapter->app->height = change->height;
    cattr_monitor_notify_all(&adapter->app->monitor);
    cattr_monitor_unlock(&adapter->app->monitor);
    return glfw_target_result(STATUS_CODE_SUCCESS, HORAPP_TARGET_SWAP);
}

CATALYST_RESULT horapp_glfw_quick_set_target(HORAPPLIB_GLFW_QUICK_APP* borrowed, const struct CRYWNLIB_WINDOW* window) {
    HORAPPLIB_APP* app = (HORAPPLIB_APP*) borrowed;
    cattr_monitor_lock(&app->monitor);
    const BOOL identical = app->frame_window == window ? TRUE : FALSE;
    cattr_monitor_unlock(&app->monitor);
    if (identical) return glfw_target_result(STATUS_CODE_SUCCESS_NOOP, HORAPP_TARGET_UNCHANGED);

    GLFW_TARGET_CHANGE change = GLFW_TARGET_CHANGE();
    change.window = window;
    CATALYST_RESULT step = run_app_command(app, glfw_prepare_target, &change, TRUE);
    if (!status_code_is_success(step.status)) return glfw_target_result(step.status, HORAPP_TARGET_PREPARE, step.detail);

    step = run_app_command(app, glfw_swap_target, &change, FALSE);
    if (!status_code_is_success(step.status)) {
        if (change.candidate != 0 && change.candidate->window != app->window) {
            const CATALYST_RESULT retired = run_app_command(app, glfw_retire_target, change.candidate, TRUE);
            if (status_code_is_fatal(retired.status)) return glfw_target_result(retired.status, HORAPP_TARGET_RETIRE, retired.detail);
        }
        return glfw_target_result(step.status, HORAPP_TARGET_SWAP, step.detail);
    }

    if (change.retired != 0) {
        step = run_app_command(app, glfw_retire_target, change.retired, TRUE);
        if (!status_code_is_success(step.status)) {
            stop_app(app);
            return glfw_target_result(step.status, HORAPP_TARGET_RETIRE, step.detail);
        }
    }
    return glfw_target_result(STATUS_CODE_SUCCESS, HORAPP_TARGET_SUCCESS);
}

#if CATALYST_SUPPORTS_DOUBLE
static CATALYST_RESULT glfw_set_average_timing_command(void* renderer, void* context, UINT, UINT, BOOL*) {
    lumgl_renderer_set_average_timing(&((GLFW_OPENGL_ADAPTER*) renderer)->renderer, *(const BOOL*) context);
    return RESULT(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_TIMING_SET, 0, 0);
}

struct GLFW_AVERAGE_TIMING {
    DOUBLE* average_ticks;
    ULONG* frequency;
};

static CATALYST_RESULT glfw_get_average_timing_command(void* renderer, void* context, UINT, UINT, BOOL*) {
    GLFW_AVERAGE_TIMING* request = (GLFW_AVERAGE_TIMING*) context;
    lumgl_renderer_get_average_timing(&((GLFW_OPENGL_ADAPTER*) renderer)->renderer, request->average_ticks, request->frequency);
    return RESULT(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_GLFW_TIMING_GET, 0, 0);
}

CATALYST_RESULT horapp_glfw_quick_set_average_timing(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_BOOL enabled) {
    return glfw_forward_command(app, glfw_set_average_timing_command, &enabled, HORAPP_CONTEXT_GLFW_TIMING_SET);
}

CATALYST_RESULT horapp_glfw_quick_get_average_timing(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_DOUBLE* average_ticks, CATALYST_ULONG* frequency) {
    *average_ticks = (DOUBLE) 0;
    *frequency = 0;
    GLFW_AVERAGE_TIMING request = { average_ticks, frequency };
    return glfw_forward_command(app, glfw_get_average_timing_command, &request, HORAPP_CONTEXT_GLFW_TIMING_GET);
}
#endif

const struct CRYWNLIB_WINDOW* horapp_glfw_quick_get_window(const HORAPPLIB_GLFW_QUICK_APP* app) {
    return (const CRYWNLIB_WINDOW*) ((const HORAPPLIB_APP*) app)->window;
}

void horapp_glfw_quick_get_framebuffer_size(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_UINT* width, CATALYST_UINT* height) {
    horapp_app_get_framebuffer_size((HORAPPLIB_APP*) app, width, height);
}

void horapp_glfw_quick_set_clear_color(HORAPPLIB_GLFW_QUICK_APP* borrowed, LUMRDLIB_PIXEL color) {
    HORAPPLIB_APP* app = (HORAPPLIB_APP*) borrowed;
    cattr_monitor_lock(&app->monitor);
    app->red = color.red;
    app->green = color.green;
    app->blue = color.blue;
    app->alpha = color.alpha;
    cattr_monitor_unlock(&app->monitor);
}

CATALYST_BOOL horapp_glfw_quick_is_closing(HORAPPLIB_GLFW_QUICK_APP* app) {
    return horapp_app_is_closing((HORAPPLIB_APP*) app);
}

void horapp_glfw_quick_request_exit(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_INT exit_code) {
    horapp_app_request_exit((HORAPPLIB_APP*) app, exit_code);
}

#endif
