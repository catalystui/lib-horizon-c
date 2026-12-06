#ifndef HORAPPLIB_H
#define HORAPPLIB_H

#include "catalyst.h"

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

#ifdef __cplusplus
}
#endif

#endif
