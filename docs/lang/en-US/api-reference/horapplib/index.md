# HORAPPLIB

Runs the lifecycle of a single-window application with caller-provided operations.

**C header:** `horapplib.h`  
**C++ header:** `horapplib.hpp`  
**C++ namespace:** `catalyst`  
**Library:** `horapp`  
**Dependencies:** Catalyst Core (C ABI foundations); the optional GLFW/OpenGL entry also uses Crystal GLFW3, Lumen OpenGL, and Core threading.

## Usage Notes

Callbacks execute synchronously on the calling thread; callbacks coordinate backend thread ownership. Horizon does not retain the table or context, start threads, select a renderer, or process events outside the wait callback.

## Types

- [HORAPPLIB_STEP](#horapplib_step)
- [HORAPPLIB_LIFECYCLE](#horapplib_lifecycle)
- [HORAPPLIB_GLFW_OPENGL_OPTIONS](#horapplib_glfw_opengl_options)

## Functions

- [horapp_run](#horapp_run)
- [horapp_glfw_opengl_run](#horapp_glfw_opengl_run)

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

### HORAPPLIB_GLFW_OPENGL_OPTIONS

Options for a continuously rendered GLFW/OpenGL window.

<span data-heading-badge="HORAPPLIB_GLFW_OPENGL" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_GLFW_OPENGL to be 1"></span>

```c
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
```

**Fields:**\
`title`: Null-terminated borrowed UTF-8 window title, or null for Crystal's default title.\
`width`: Initial positive window width in logical pixels.\
`height`: Initial positive window height in logical pixels.\
`red`, `green`, `blue`, `alpha`: Clear color channels, each ranging from 0 to 255.\
`vsync`: Whether to request synchronizing buffer swaps with vertical refresh.\
`target_fps`: Maximum requested frames per second; zero disables the software frame-rate cap independently of VSync.

**C++ equivalent:** `GLFW_OPENGL_OPTIONS`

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

### horapp_glfw_opengl_run

Runs a GLFW/OpenGL window on the Crystal owner thread. Presents the first frame before showing the window, then services input and renders until closure. The renderer lifecycle ends and the close subscription is removed before the window is released. Crystal owns the surface and event pump; Lumen owns bounds, clearing, presentation, and frame scheduling.

<span data-heading-badge="HORAPPLIB_GLFW_OPENGL" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_GLFW_OPENGL to be 1"></span>

```c
CATALYST_RESULT horapp_glfw_opengl_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options);
```

**Parameters:**\
`options`: Non-null pointer to options. The options and title storage must remain valid throughout the call. Call on the Linux x64 GLFW owner thread with a real display and do not call from a Crystal event callback.

The application returns without showing the window if the initial framebuffer cannot be presented. During later iterations, a minimized framebuffer or a frame that is not yet due is not a failure. Horizon uses Lumen’s remaining frame time to wait on the window dispatcher, capped at four milliseconds so lower frame rates do not delay native event processing. VSync warnings are retained without stopping the frame loop; more severe failures supersede warnings.

To build the entry, enable `CATALYST_HORIZON_BUILD_GLFW_OPENGL` and add the GLFW-enabled Crystal and OpenGL-enabled Lumen projects before Horizon. The resulting CMake target defines `HORAPPLIB_GLFW_OPENGL` for consumers. This entry is available only for Linux x64 with OpenGL-capable GLFW.

**Context:** `0x02`

| Result | Status | Operation | Detail |
| --- | --- | --- | --- |
| `0x00020000` | Success | Completed the GLFW/OpenGL app | — |
| `0xSS0201DD` | Selected dependency status | Create hidden window | Dependency detail |
| `0xSS0202DD` | Selected dependency status | Set up renderer | Dependency detail |
| `0xSS0203DD` | Selected dependency status | Present first frame | Dependency detail |
| `0x82020301` | Invalid state | Present first frame | The initial framebuffer was not presented |
| `0xSS0204DD` | Selected dependency status | Show window | Dependency detail |
| `0xSS0205DD` | Selected dependency status | Pump and render until close | Dependency detail |
| `0xSS0207DD` | Selected dependency status | Release window | Dependency detail |

`SS` is the reported warning, error, or fatal status byte and `DD` is its detail byte.

**C++ equivalent:** `glfw_opengl_run`
