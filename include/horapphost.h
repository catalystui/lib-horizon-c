#ifndef HORAPPHOST_H
#define HORAPPHOST_H

#include "horapplib.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Associates an implementation with a caller-defined numeric role and identifier. */
typedef struct HORAPPLIB_ROLE_ENTRY {
    CATALYST_BYTE role;
    CATALYST_NUINT id;
    const void* implementation;
} HORAPPLIB_ROLE_ENTRY;

/** Stores a bounded collection of roles in caller-owned memory. */
typedef struct HORAPPLIB_ROLE_TABLE {
    HORAPPLIB_ROLE_ENTRY* entries;
    CATALYST_NUINT capacity;
    CATALYST_NUINT count;
} HORAPPLIB_ROLE_TABLE;

/** Initializes an empty table backed by caller storage. */
HORAPPLIB_API void horapp_role_table_init(HORAPPLIB_ROLE_TABLE* table, HORAPPLIB_ROLE_ENTRY* entries, CATALYST_NUINT capacity);

/** Registers an implementation or reports a conflicting identifier or full table. */
HORAPPLIB_API CATALYST_RESULT horapp_role_register(HORAPPLIB_ROLE_TABLE* table, CATALYST_BYTE role, CATALYST_NUINT id, const void* implementation);

/** Returns an exact numbered implementation first, then tries the explicit fallback identifiers in order. */
HORAPPLIB_API const void* horapp_role_lookup(const HORAPPLIB_ROLE_TABLE* table, CATALYST_BYTE role, CATALYST_NUINT exact, const CATALYST_NUINT* fallbacks, CATALYST_NUINT fallback_count);

#if defined(HORAPPLIB_COMPOSITION_AVAILABLE) && HORAPPLIB_COMPOSITION_AVAILABLE

/** Identifies an active windowless application. */
typedef struct HORAPPLIB_HEADLESS HORAPPLIB_HEADLESS;

/** Runs a windowless application body on its own worker. */
typedef CATALYST_INT (*HORAPPLIB_HEADLESS_RUN)(HORAPPLIB_HEADLESS* host, void* context);

/** Performs an invocation on the captured owner thread. */
typedef void (*HORAPPLIB_OWNER_WORK)(void* arguments);

/** Runs a windowless body and services its bounded dispatcher on the calling thread. */
HORAPPLIB_API CATALYST_RESULT horapp_headless_run(CATALYST_NUINT capacity, HORAPPLIB_HEADLESS_RUN run, void* context, CATALYST_INT* exit_code);

/** Submits an invocation to the owner, optionally awaiting its completion. */
HORAPPLIB_API CATALYST_RESULT horapp_headless_dispatch(HORAPPLIB_HEADLESS* host, HORAPPLIB_OWNER_WORK work, void* arguments, CATALYST_BOOL wait, CATALYST_NUINT timeout);

/** Closes admission and selects the first requested application exit code. */
HORAPPLIB_API void horapp_headless_request_exit(HORAPPLIB_HEADLESS* host, CATALYST_INT exit_code);

#endif

#ifdef __cplusplus
}
#endif

#endif
