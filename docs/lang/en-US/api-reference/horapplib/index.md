# HORAPPLIB

Runs the lifecycle of a single-window application with caller-provided operations.

**C header:** `horapplib.h`  
**C++ header:** `horapplib.hpp`  
**C++ namespace:** `catalyst`  
**Library:** `horapp`  
**Dependencies:** Catalyst Core (C ABI foundations)

## Usage Notes

Callbacks execute synchronously on the calling thread; callbacks coordinate backend thread ownership. Horizon does not retain the table or context, start threads, select a renderer, or process events outside the wait callback.

## Types

- [HORAPPLIB_STEP](#horapplib_step)
- [HORAPPLIB_LIFECYCLE](#horapplib_lifecycle)

## Functions

- [horapp_run](#horapp_run)

## Type Details

### HORAPPLIB_STEP

A lifecycle step. A success or warning means the callback established its postcondition. A failed creator releases partial state before returning; a cleanup callback attempts release of every resource it owns. Horizon does not retry callbacks.

```c
typedef CATALYST_RESULT (*HORAPPLIB_STEP)(void* context);
```

**C++ equivalent:** `APP_STEP`

### HORAPPLIB_LIFECYCLE

The required app operations. Every callback must be non-null. The table must remain valid throughout the run.

```c
typedef struct HORAPPLIB_LIFECYCLE {
    HORAPPLIB_STEP create_hidden_window;
    HORAPPLIB_STEP create_renderer;
    HORAPPLIB_STEP present_first_frame;
    HORAPPLIB_STEP show_window;
    HORAPPLIB_STEP wait_for_close;
    HORAPPLIB_STEP destroy_renderer;
    HORAPPLIB_STEP destroy_window;
} HORAPPLIB_LIFECYCLE;
```

**Fields:**  
`create_hidden_window`: Creates the window hidden.  
`create_renderer`: Creates the renderer connected to the hidden window.  
`present_first_frame`: Presents one frame or reports that it could not be presented.  
`show_window`: Shows the window.  
`wait_for_close`: Services the application until the window closes.  
`destroy_renderer`: Releases the renderer while window storage still exists.  
`destroy_window`: Releases the window, whether already closed or still open.

**C++ equivalent:** `APP_LIFECYCLE`

## Function Details

### horapp_run

Creates the hidden window and renderer, presents its first frame, shows the window, waits for close, and destroys the renderer before the window. A forward error or fatal status skips remaining forward steps and only tears down resources whose creation completed with success or warning.

```c
CATALYST_RESULT horapp_run(const HORAPPLIB_LIFECYCLE* lifecycle, void* context);
```

**Parameters:**  
`lifecycle`: Non-null pointer to an initialized lifecycle table.  
`context`: Passed unchanged to callbacks. May be null if all callbacks permit it; otherwise it and referenced storage must remain valid throughout the run.

Reports the first callback result of the most severe level observed, ignoring successful steps and including cleanup steps. Preserves the callback status and detail and records Horizon's context and step. `SS` is a warning, error, or fatal status byte and `DD` is the selected callback's detail byte.

**Context:** `0x01`

| Result | Status | Operation | Detail |
| --- | --- | --- | --- |
| `0x00010000` | Success | Completed the lifecycle | — |
| `0xSS0101DD` | Selected callback status | create hidden window | Callback detail |
| `0xSS0102DD` | Selected callback status | create renderer | Callback detail |
| `0xSS0103DD` | Selected callback status | present first frame | Callback detail |
| `0xSS0104DD` | Selected callback status | show window | Callback detail |
| `0xSS0105DD` | Selected callback status | wait for close | Callback detail |
| `0xSS0106DD` | Selected callback status | destroy renderer | Callback detail |
| `0xSS0107DD` | Selected callback status | destroy window | Callback detail |

**C++ equivalent:** `app_run`
