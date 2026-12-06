#ifndef HORAPPHOST_HPP
#define HORAPPHOST_HPP

#include "horapplib.hpp"
#include "horapphost.h"

namespace catalyst {
    typedef ::HORAPPLIB_ROLE_ENTRY APP_ROLE_ENTRY;
    typedef ::HORAPPLIB_ROLE_TABLE APP_ROLE_TABLE;

    inline void app_role_table_init(APP_ROLE_TABLE* table, APP_ROLE_ENTRY* entries, NUINT capacity) {
        ::horapp_role_table_init(table, entries, capacity);
    }

    inline RESULT app_role_register(APP_ROLE_TABLE* table, BYTE role, NUINT id, const void* implementation) {
        return ::horapp_role_register(table, role, id, implementation);
    }

    inline const void* app_role_lookup(const APP_ROLE_TABLE* table, BYTE role, NUINT exact, const NUINT* fallbacks, NUINT fallback_count) {
        return ::horapp_role_lookup(table, role, exact, fallbacks, fallback_count);
    }

    #if defined(HORAPPLIB_COMPOSITION_AVAILABLE) && HORAPPLIB_COMPOSITION_AVAILABLE
    typedef ::HORAPPLIB_HEADLESS HEADLESS_APP;
    typedef ::HORAPPLIB_HEADLESS_RUN HEADLESS_RUN;
    typedef ::HORAPPLIB_OWNER_WORK OWNER_WORK;

    inline RESULT headless_run(NUINT capacity, HEADLESS_RUN run, void* context, INT* exit_code) {
        return ::horapp_headless_run(capacity, run, context, exit_code);
    }

    inline RESULT headless_dispatch(HEADLESS_APP* host, OWNER_WORK work, void* arguments, BOOL wait, NUINT timeout) {
        return ::horapp_headless_dispatch(host, work, arguments, wait, timeout);
    }

    inline void headless_request_exit(HEADLESS_APP* host, INT exit_code) {
        ::horapp_headless_request_exit(host, exit_code);
    }
    #endif
}

#endif
