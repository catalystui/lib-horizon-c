#include "horapphost.h"
#include "catalyst.hpp"

#if defined(HORAPPLIB_COMPOSITION_AVAILABLE) && HORAPPLIB_COMPOSITION_AVAILABLE
    #include "catmmlib.hpp"
    #include "cattrlib.hpp"
#endif

using namespace catalyst;

enum {
    HORAPP_CONTEXT_ROLE_REGISTER = 0x0E,
    HORAPP_ROLE_REGISTERED = 0x00,
    HORAPP_ROLE_UNCHANGED = 0x01,
    HORAPP_ROLE_CONFLICT = 0x02,
    HORAPP_ROLE_FULL = 0x03
};

void horapp_role_table_init(HORAPPLIB_ROLE_TABLE* table, HORAPPLIB_ROLE_ENTRY* entries, CATALYST_NUINT capacity) {
    table->entries = entries;
    table->capacity = capacity;
    table->count = 0;
}

static const HORAPPLIB_ROLE_ENTRY* find_role(const HORAPPLIB_ROLE_TABLE* table, BYTE role, NUINT id) {
    for (NUINT index = 0; index < table->count; ++index) {
        const HORAPPLIB_ROLE_ENTRY* entry = table->entries + index;
        if (entry->role == role && entry->id == id) return entry;
    }
    return 0;
}

CATALYST_RESULT horapp_role_register(HORAPPLIB_ROLE_TABLE* table, CATALYST_BYTE role, CATALYST_NUINT id, const void* implementation) {
    const HORAPPLIB_ROLE_ENTRY* existing = find_role(table, role, id);
    if (existing != 0) {
        if (existing->implementation == implementation) return RESULT(STATUS_CODE_SUCCESS_NOOP, HORAPP_CONTEXT_ROLE_REGISTER, HORAPP_ROLE_UNCHANGED, 0);
        return RESULT(STATUS_CODE_ERROR_INVALID_STATE, HORAPP_CONTEXT_ROLE_REGISTER, HORAPP_ROLE_CONFLICT, 0);
    }
    if (table->count == table->capacity) return RESULT(STATUS_CODE_ERROR_BUFFER_OVERFLOW, HORAPP_CONTEXT_ROLE_REGISTER, HORAPP_ROLE_FULL, 0);
    HORAPPLIB_ROLE_ENTRY* entry = table->entries + table->count;
    entry->role = role;
    entry->id = id;
    entry->implementation = implementation;
    ++table->count;
    return RESULT(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_ROLE_REGISTER, HORAPP_ROLE_REGISTERED, 0);
}

const void* horapp_role_lookup(const HORAPPLIB_ROLE_TABLE* table, CATALYST_BYTE role, CATALYST_NUINT exact, const CATALYST_NUINT* fallbacks, CATALYST_NUINT fallback_count) {
    const HORAPPLIB_ROLE_ENTRY* match = find_role(table, role, exact);
    if (match != 0) return match->implementation;
    for (NUINT index = 0; index < fallback_count; ++index) {
        match = find_role(table, role, fallbacks[index]);
        if (match != 0) return match->implementation;
    }
    return 0;
}

#if defined(HORAPPLIB_COMPOSITION_AVAILABLE) && HORAPPLIB_COMPOSITION_AVAILABLE

enum {
    HORAPP_CONTEXT_HEADLESS_RUN = 0x0F,
    HORAPP_CONTEXT_HEADLESS_DISPATCH = 0x10,
    HORAPP_HEADLESS_COMPLETE = 0x00,
    HORAPP_HEADLESS_CAPACITY = 0x01,
    HORAPP_HEADLESS_ALLOCATE = 0x02,
    HORAPP_HEADLESS_MONITOR_CREATE = 0x03,
    HORAPP_HEADLESS_PROCESS_CAPTURE = 0x04,
    HORAPP_HEADLESS_OWNER_CAPTURE = 0x05,
    HORAPP_HEADLESS_DISPATCHER_CREATE = 0x06,
    HORAPP_HEADLESS_WORKER_CREATE = 0x07,
    HORAPP_HEADLESS_WORKER_START = 0x08,
    HORAPP_HEADLESS_OWNER_WAIT = 0x09,
    HORAPP_HEADLESS_OWNER_POLL = 0x0A,
    HORAPP_HEADLESS_WORKER_JOIN = 0x0B,
    HORAPP_HEADLESS_WORKER_FINISHED = 0x0C,
    HORAPP_HEADLESS_WORKER_FREE = 0x0D,
    HORAPP_HEADLESS_DISPATCHER_FREE = 0x0E,
    HORAPP_HEADLESS_OWNER_FREE = 0x0F,
    HORAPP_HEADLESS_PROCESS_FREE = 0x10,
    HORAPP_HEADLESS_MONITOR_FREE = 0x11,
    HORAPP_HEADLESS_FREE = 0x12,
    HORAPP_HEADLESS_DISPATCHED = 0x00,
    HORAPP_HEADLESS_DISPATCH_FAILED = 0x01
};

struct HORAPPLIB_HEADLESS {
    HORAPPLIB_HEADLESS_RUN run;
    POINTERW context;
    PROCESS process;
    THREAD owner;
    THREAD worker;
    MONITOR monitor;
    DISPATCHER dispatcher;
    INT exit_code;
    BOOL exit_requested;
    BOOL worker_finished;
};

static BOOL note_step(RESULT* selected, const CATALYST_RESULT* step, OPERATION_CODE operation) {
    if (status_code_is_success(step->status)) return TRUE;
    if (status_code_is_success(selected->status) ||
        (status_code_is_warning(selected->status) && !status_code_is_warning(step->status)) ||
        (!status_code_is_fatal(selected->status) && status_code_is_fatal(step->status))) {
        *selected = RESULT(step->status, HORAPP_CONTEXT_HEADLESS_RUN, operation, step->detail);
    }
    return status_code_is_warning(step->status);
}

void horapp_headless_request_exit(HORAPPLIB_HEADLESS* host, CATALYST_INT exit_code) {
    cattr_monitor_lock(&host->monitor);
    if (!host->exit_requested) {
        host->exit_requested = TRUE;
        host->exit_code = exit_code;
        /* This dispatcher has no subscribers and its valid close is infallible. */
        cattr_dispatcher_close(&host->dispatcher);
    }
    cattr_monitor_unlock(&host->monitor);
}

CATALYST_RESULT horapp_headless_dispatch(HORAPPLIB_HEADLESS* host, HORAPPLIB_OWNER_WORK work, void* arguments, CATALYST_BOOL wait, CATALYST_NUINT timeout) {
    const CATALYST_RESULT step = cattr_dispatcher_submit(&host->dispatcher, (POINTERX) work, arguments, wait, timeout);
    if (status_code_is_success(step.status)) return RESULT(step.status, HORAPP_CONTEXT_HEADLESS_DISPATCH, HORAPP_HEADLESS_DISPATCHED, 0);
    return RESULT(step.status, HORAPP_CONTEXT_HEADLESS_DISPATCH, HORAPP_HEADLESS_DISPATCH_FAILED, step.detail);
}

static void headless_body(POINTERW context) {
    HORAPPLIB_HEADLESS* host = (HORAPPLIB_HEADLESS*) context;
    const INT code = host->run(host, host->context);
    horapp_headless_request_exit(host, code);
    cattr_monitor_lock(&host->monitor);
    host->worker_finished = TRUE;
    cattr_monitor_notify_all(&host->monitor);
    cattr_monitor_unlock(&host->monitor);
}

static BOOL already_exiting(HORAPPLIB_HEADLESS* host) {
    cattr_monitor_lock(&host->monitor);
    const BOOL exiting = host->exit_requested;
    cattr_monitor_unlock(&host->monitor);
    return exiting;
}

static void dispatch_on_owner(HORAPPLIB_HEADLESS* host, RESULT* selected) {
    for (;;) {
        CATALYST_RESULT step = cattr_dispatcher_wait(&host->dispatcher, CATALYST_NUINT_MAX);
        if (step.status == STATUS_CODE_ERROR_INTERRUPTED && already_exiting(host)) return;
        if (!note_step(selected, &step, HORAPP_HEADLESS_OWNER_WAIT)) break;

        step = cattr_dispatcher_poll(&host->dispatcher);
        if (step.status == STATUS_CODE_ERROR_INTERRUPTED && already_exiting(host)) return;
        if (!note_step(selected, &step, HORAPP_HEADLESS_OWNER_POLL)) break;
    }
    /* End admission before joining so blocked submissions can return. */
    cattr_dispatcher_close(&host->dispatcher);
}

static BOOL worker_finished(POINTERW context) {
    return ((HORAPPLIB_HEADLESS*) context)->worker_finished;
}

static void wait_for_body_return(HORAPPLIB_HEADLESS* host, RESULT* selected) {
    /* A failed native join cannot authorize freeing its dependent objects. Wait
       for the callback before releasing borrowed caller arguments nonetheless. */
    for (;;) {
        cattr_monitor_lock(&host->monitor);
        CATALYST_RESULT step = cattr_monitor_wait(&host->monitor, CATALYST_NUINT_MAX, worker_finished, host);
        const BOOL finished = host->worker_finished;
        cattr_monitor_unlock(&host->monitor);
        note_step(selected, &step, HORAPP_HEADLESS_WORKER_FINISHED);
        if (finished) return;
    }
}

/* Every zero-initialized Core owner supports release on empty or failed setup. */
static void dispose_headless(HORAPPLIB_HEADLESS* host, RESULT* selected) {
    CATALYST_RESULT step = cattr_thread_free(&host->worker);
    if (!note_step(selected, &step, HORAPP_HEADLESS_WORKER_FREE)) return;
    step = cattr_dispatcher_free(&host->dispatcher);
    if (!note_step(selected, &step, HORAPP_HEADLESS_DISPATCHER_FREE)) return;
    step = cattr_thread_free(&host->owner);
    if (!note_step(selected, &step, HORAPP_HEADLESS_OWNER_FREE)) return;
    step = cattr_process_free(&host->process);
    if (!note_step(selected, &step, HORAPP_HEADLESS_PROCESS_FREE)) return;
    step = cattr_monitor_free(&host->monitor);
    if (!note_step(selected, &step, HORAPP_HEADLESS_MONITOR_FREE)) return;
    step = catmm_free(host);
    note_step(selected, &step, HORAPP_HEADLESS_FREE);
}

static BOOL start_headless(HORAPPLIB_HEADLESS* host, NUINT capacity, RESULT* selected) {
    CATALYST_RESULT step = cattr_monitor_create(&host->monitor);
    if (!note_step(selected, &step, HORAPP_HEADLESS_MONITOR_CREATE)) return FALSE;
    step = cattr_process_current(&host->process);
    if (!note_step(selected, &step, HORAPP_HEADLESS_PROCESS_CAPTURE)) return FALSE;
    step = cattr_thread_current(&host->owner, &host->process);
    if (!note_step(selected, &step, HORAPP_HEADLESS_OWNER_CAPTURE)) return FALSE;
    step = cattr_dispatcher_create(&host->dispatcher, &host->owner, 0, capacity);
    if (!note_step(selected, &step, HORAPP_HEADLESS_DISPATCHER_CREATE)) return FALSE;
    step = cattr_thread_create(&host->worker, &host->process, (POINTERX) headless_body, host);
    if (!note_step(selected, &step, HORAPP_HEADLESS_WORKER_CREATE)) {
        cattr_dispatcher_close(&host->dispatcher);
        return FALSE;
    }
    step = cattr_thread_start(&host->worker);
    if (!note_step(selected, &step, HORAPP_HEADLESS_WORKER_START)) {
        cattr_dispatcher_close(&host->dispatcher);
        return FALSE;
    }
    return TRUE;
}

CATALYST_RESULT horapp_headless_run(CATALYST_NUINT capacity, HORAPPLIB_HEADLESS_RUN run, void* context, CATALYST_INT* exit_code) {
    *exit_code = 0;
    if (capacity == 0) return RESULT(STATUS_CODE_ERROR_INVALID_ARGUMENT, HORAPP_CONTEXT_HEADLESS_RUN, HORAPP_HEADLESS_CAPACITY, 0);
    RESULT selected(STATUS_CODE_SUCCESS, HORAPP_CONTEXT_HEADLESS_RUN, HORAPP_HEADLESS_COMPLETE, 0);
    POINTERW storage;
    CATALYST_RESULT step = catmm_alloc(&storage, (NUINT) sizeof(HORAPPLIB_HEADLESS));
    if (!note_step(&selected, &step, HORAPP_HEADLESS_ALLOCATE)) return selected;

    HORAPPLIB_HEADLESS* host = (HORAPPLIB_HEADLESS*) storage;
    const HORAPPLIB_HEADLESS initialized = HORAPPLIB_HEADLESS();
    *host = initialized;
    host->run = run;
    host->context = context;
    if (start_headless(host, capacity, &selected)) {
        dispatch_on_owner(host, &selected);
        step = cattr_thread_wait(&host->worker);
        note_step(&selected, &step, HORAPP_HEADLESS_WORKER_JOIN);
        if (!status_code_is_success(step.status)) {
            wait_for_body_return(host, &selected);
            *exit_code = host->exit_code;
            return selected;
        }
        *exit_code = host->exit_code;
    }
    dispose_headless(host, &selected);
    return selected;
}

#endif
