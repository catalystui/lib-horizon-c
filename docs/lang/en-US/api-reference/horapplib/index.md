# HORAPPLIB

Runs the lifecycle of a single-window application with caller-provided operations.

**C headers:** `horapplib.h`, `horapphost.h`\
**C++ headers:** `horapplib.hpp`, `horapphost.hpp`\
**C++ namespace:** `catalyst`  
**Library:** `horapp`  
**Dependencies:** Catalyst Core (C ABI foundations). Composition uses Core threading and memory; the GLFW/OpenGL roles also use Crystal GLFW3 and Lumen OpenGL.

## Usage Notes

The simple `horapp_run` is synchronous; it does not start threads or select a renderer.

### Threaded Composition

Enable `CATALYST_HORIZON_BUILD_COMPOSITION` for threaded composition without Crystal or Lumen. The GLFW/OpenGL option automatically enables composition as well. Both define `HORAPPLIB_COMPOSITION_AVAILABLE` for consumers.

The owner thread creates the hidden window, connects the surface, services events and shows the window after the renderer presents. The render worker binds the surface, starts and steps the renderer, stops it, and unbinds it. The separate application worker is optional. With a first-frame hook, further rendering waits until the owner has shown the window successfully. `serialize_native` serializes owner poll/show and the render callbacks that access the native drawable. Owner wait is bounded and outside the gate.

A successful creator or one returning a warning must set its non-null output handle. A failed creator must unwind its own partial changes. Horizon unwinds completed stages in reverse and reports the highest severity observed; ties retain the first selected result, with worker results incorporated at join. Disconnect/close do not run if the binding or thread cannot be released safely. If disconnect itself fails, Horizon does not close a potentially borrowed window. Role handles and the app callback context remain borrowed only until their documented lifecycle ends.

The role tables are local to each app. There is no global registry or backend-name lookup. The same host runs the library's GLFW/OpenGL convenience path and caller composites; native handles are exchanged only between compatible roles.

### Windowless host and role lookup

With composition enabled, `horapp_headless_run` captures the owner thread without opening a window. The role table is independently available, including when composition is disabled. It selects caller-configured implementations for known roles; it does not instantiate or register them globally. A caller may use the selected descriptors to fill the graphical composition table without an implicit resolver.

## Types

- [HORAPPLIB_ROLE_ENTRY](#horapplib_role_entry)
- [HORAPPLIB_ROLE_TABLE](#horapplib_role_table)
- [HORAPPLIB_HEADLESS](#horapplib_headless)
- [HORAPPLIB_HEADLESS_RUN](#horapplib_headless_run)
- [HORAPPLIB_OWNER_WORK](#horapplib_owner_work)
- [HORAPPLIB_APP](#horapplib_app)
- [HORAPPLIB_APP_RUN](#horapplib_app_run)
- [HORAPPLIB_APP_FIRST_FRAME](#horapplib_app_first_frame)
- [HORAPPLIB_RENDER_COMMAND](#horapplib_render_command)
- [HORAPPLIB_WINDOW_ROLE](#horapplib_window_role)
- [HORAPPLIB_SURFACE_ROLE](#horapplib_surface_role)
- [HORAPPLIB_RENDERER_ROLE](#horapplib_renderer_role)
- [HORAPPLIB_COMPOSITION](#horapplib_composition)
- [HORAPPLIB_GLFW_OPENGL_ADAPTER](#horapplib_glfw_opengl_adapter)
- [HORAPPLIB_STEP](#horapplib_step)
- [HORAPPLIB_LIFECYCLE](#horapplib_lifecycle)
- [HORAPPLIB_GLFW_OPENGL_OPTIONS](#horapplib_glfw_opengl_options)
- [HORAPPLIB_GLFW_QUICK_APP](#horapplib_glfw_quick_app)
- [HORAPPLIB_GLFW_QUICK_RUN](#horapplib_glfw_quick_run)
- [HORAPPLIB_GLFW_QUICK_FIRST_FRAME](#horapplib_glfw_quick_first_frame)

## Functions

- [horapp_role_table_init](#horapp_role_table_init)
- [horapp_role_register](#horapp_role_register)
- [horapp_role_lookup](#horapp_role_lookup)
- [horapp_headless_run](#horapp_headless_run)
- [horapp_headless_dispatch](#horapp_headless_dispatch)
- [horapp_headless_request_exit](#horapp_headless_request_exit)
- [horapp_run](#horapp_run)
- [horapp_run_composed](#horapp_run_composed)
- [horapp_run_composed_with_dispatcher](#horapp_run_composed_with_dispatcher)
- [horapp_app_run_renderer_command](#horapp_app_run_renderer_command)
- [horapp_app_get_framebuffer_size](#horapp_app_get_framebuffer_size)
- [horapp_app_is_closing](#horapp_app_is_closing)
- [horapp_app_request_exit](#horapp_app_request_exit)
- [horapp_glfw_opengl_adapter_create](#horapp_glfw_opengl_adapter_create)
- [horapp_glfw_opengl_adapter_free](#horapp_glfw_opengl_adapter_free)
- [horapp_glfw_opengl_run](#horapp_glfw_opengl_run)
- [horapp_glfw_opengl_run_with_layers](#horapp_glfw_opengl_run_with_layers)
- [horapp_glfw_opengl_quick_run](#horapp_glfw_opengl_quick_run)
- [horapp_glfw_opengl_quick_run_with_first_frame](#horapp_glfw_opengl_quick_run_with_first_frame)
- [horapp_glfw_opengl_quick_run_with_renderer_controls](#horapp_glfw_opengl_quick_run_with_renderer_controls)
- [horapp_glfw_opengl_quick_run_on_demand](#horapp_glfw_opengl_quick_run_on_demand)
- [horapp_glfw_quick_register_layer](#horapp_glfw_quick_register_layer)
- [horapp_glfw_quick_unregister_layer](#horapp_glfw_quick_unregister_layer)
- [horapp_glfw_quick_render](#horapp_glfw_quick_render)
- [horapp_glfw_quick_clear](#horapp_glfw_quick_clear)
- [horapp_glfw_quick_set_target](#horapp_glfw_quick_set_target)
- [horapp_glfw_quick_set_average_timing](#horapp_glfw_quick_set_average_timing)
- [horapp_glfw_quick_get_average_timing](#horapp_glfw_quick_get_average_timing)
- [horapp_glfw_quick_get_window](#horapp_glfw_quick_get_window)
- [horapp_glfw_quick_get_framebuffer_size](#horapp_glfw_quick_get_framebuffer_size)
- [horapp_glfw_quick_set_clear_color](#horapp_glfw_quick_set_clear_color)
- [horapp_glfw_quick_is_closing](#horapp_glfw_quick_is_closing)
- [horapp_glfw_quick_request_exit](#horapp_glfw_quick_request_exit)

## Type Details

### HORAPPLIB_ROLE_ENTRY

One caller-defined numeric role and identifier with a non-null implementation pointer. An implementation may be an object containing a compatible role callback table; the catalog does not own or invoke it.

```c
typedef struct HORAPPLIB_ROLE_ENTRY {
    CATALYST_BYTE role;
    CATALYST_NUINT id;
    const void* implementation;
} HORAPPLIB_ROLE_ENTRY;
```

**C++ equivalent:** `APP_ROLE_ENTRY`

### HORAPPLIB_ROLE_TABLE

Bounded caller-owned storage. Only the first `count` entries are initialized. Do not mutate the backing entries directly while using the table. Serialize writes; concurrent read-only lookups are allowed while the table and implementations stay live.

```c
typedef struct HORAPPLIB_ROLE_TABLE {
    HORAPPLIB_ROLE_ENTRY* entries;
    CATALYST_NUINT capacity;
    CATALYST_NUINT count;
} HORAPPLIB_ROLE_TABLE;
```

**C++ equivalent:** `APP_ROLE_TABLE`

### HORAPPLIB_HEADLESS

Opaque, active windowless host borrowed by the app body and its owner work. Do not retain or use it after the body and all submissions complete.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
typedef struct HORAPPLIB_HEADLESS HORAPPLIB_HEADLESS;
```

**C++ equivalent:** `HEADLESS_APP`

### HORAPPLIB_HEADLESS_RUN

Required body on a distinct worker. Returning any code, including zero, requests shutdown and supplies that code if no earlier explicit request won. If the owner requests exit first, return normally after pending dispatches are cancelled.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
typedef CATALYST_INT (*HORAPPLIB_HEADLESS_RUN)(HORAPPLIB_HEADLESS* host, void* context);
```

**C++ equivalent:** `HEADLESS_RUN`

### HORAPPLIB_OWNER_WORK

Work callback on the captured owner thread. It returns normally and must not wait for the app worker to finish while that worker is awaiting this invocation.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
typedef void (*HORAPPLIB_OWNER_WORK)(void* arguments);
```

**C++ equivalent:** `OWNER_WORK`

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

### HORAPPLIB_APP

Borrowed running application handle. Do not retain it or publish it to an unrelated thread.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
typedef struct HORAPPLIB_APP HORAPPLIB_APP;
```

**C++ equivalent:** `APP`

### HORAPPLIB_APP_RUN

Optional application body, run once on its own worker after renderer startup, independently of show. A nonzero result requests exit with that code; zero leaves the app running. Return normally and cooperate with close.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
typedef CATALYST_INT (*HORAPPLIB_APP_RUN)(HORAPPLIB_APP* app, void* context);
```

**C++ equivalent:** `APP_RUN`

### HORAPPLIB_APP_FIRST_FRAME

Optional callback on the render worker, invoked once after actual presentation and successful owner-thread show. Horizon holds neither the state lock nor the native drawable gate during this callback.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
typedef void (*HORAPPLIB_APP_FIRST_FRAME)(HORAPPLIB_APP* app, void* context);
```

**C++ equivalent:** `APP_FIRST_FRAME`

### HORAPPLIB_RENDER_COMMAND

Runs on the active renderer's worker between frames, with the renderer handle produced by the selected renderer role. It receives current owner-observed framebuffer dimensions (possibly zero) and an output initialized to false. Set `*presented` only after successfully presenting; a successful or warning command may provide the first presentation. The handle is borrowed during the callback only. The host monitor is not held, but a composed native drawable gate applies when selected. Do not wait for the owner, the same command's application body, or another synchronous render command.

```c
typedef CATALYST_RESULT (*HORAPPLIB_RENDER_COMMAND)(void* renderer, void* context, CATALYST_UINT width, CATALYST_UINT height, CATALYST_BOOL* presented);
```

**C++ equivalent:** `APP_RENDER_COMMAND`

### HORAPPLIB_WINDOW_ROLE

Required owner-thread callbacks. **Fields:** `context` is borrowed role configuration. `open` creates a hidden window; it may use the app to signal close while the window is live. `poll` pumps events and returns close intent and drawable extent (zeros when not drawable). `show` makes the window visible. `wait` waits for up to the supplied milliseconds without accessing serialized native state and may time out normally. `close` destroys the window after surface disconnection; it receives the same configuration as open.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
typedef struct HORAPPLIB_WINDOW_ROLE {
    void* context;
    CATALYST_RESULT (*open)(void* context, HORAPPLIB_APP* app, void** window);
    CATALYST_RESULT (*poll)(void* window, CATALYST_BOOL* closed, CATALYST_UINT* width, CATALYST_UINT* height);
    HORAPPLIB_STEP show;
    CATALYST_RESULT (*wait)(void* window, CATALYST_NUINT milliseconds);
    CATALYST_RESULT (*close)(void* context, void* window);
} HORAPPLIB_WINDOW_ROLE;
```

**C++ equivalent:** `APP_WINDOW_ROLE`

### HORAPPLIB_SURFACE_ROLE

Required surface callbacks. **Fields:** `context` holds connector settings. `connect` receives the window and produces a surface on the owner thread. `bind` and `unbind` establish and release the current render-thread binding, and may be ordinary no-ops if the surface needs no current binding. `disconnect` runs on the owner thread after worker completion and releases the surface for that window.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
typedef struct HORAPPLIB_SURFACE_ROLE {
    void* context;
    CATALYST_RESULT (*connect)(void* context, void* window, void** surface);
    HORAPPLIB_STEP bind;
    HORAPPLIB_STEP unbind;
    CATALYST_RESULT (*disconnect)(void* context, void* window, void* surface);
} HORAPPLIB_SURFACE_ROLE;
```

**C++ equivalent:** `APP_SURFACE_ROLE`

### HORAPPLIB_RENDERER_ROLE

Required rendering callbacks run on the dedicated render worker. **Fields:** `context` holds renderer settings. `start` receives the bound surface and produces a renderer. `frame` receives the latest owner-observed drawable extent; set `presented` true only after actual presentation (including a recoverable warning following successful presentation), and `wait_milliseconds` to the desired delay before stepping again (zero for immediate recheck). `stop` releases the renderer before surface unbind.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
typedef struct HORAPPLIB_RENDERER_ROLE {
    void* context;
    CATALYST_RESULT (*start)(void* context, void* surface, HORAPPLIB_APP* app, void** renderer);
    CATALYST_RESULT (*frame)(void* renderer, CATALYST_UINT width, CATALYST_UINT height, CATALYST_BOOL* presented, CATALYST_NUINT* wait_milliseconds);
    HORAPPLIB_STEP stop;
} HORAPPLIB_RENDERER_ROLE;
```

**C++ equivalent:** `APP_RENDERER_ROLE`

### HORAPPLIB_COMPOSITION

Caller-owned role tables and a flag for serializing native window and rendering operations. The tables and their configurations remain borrowed and unmodified during the run.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
typedef struct HORAPPLIB_COMPOSITION {
    HORAPPLIB_WINDOW_ROLE window;
    HORAPPLIB_SURFACE_ROLE surface;
    HORAPPLIB_RENDERER_ROLE renderer;
    CATALYST_BOOL serialize_native;
} HORAPPLIB_COMPOSITION;
```

**C++ equivalent:** `APP_COMPOSITION`

### HORAPPLIB_GLFW_OPENGL_ADAPTER

Opaque state owned by the caller through adapter creation and release. Its GLFW/OpenGL role table may be copied, but all copies borrow the same adapter.

<span data-heading-badge="HORAPPLIB_GLFW_OPENGL" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_GLFW_OPENGL to be 1"></span>

```c
typedef struct HORAPPLIB_GLFW_OPENGL_ADAPTER HORAPPLIB_GLFW_OPENGL_ADAPTER;
```

**C++ equivalent:** `GLFW_OPENGL_ADAPTER`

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

### HORAPPLIB_GLFW_QUICK_APP

Opaque borrowed application handle. Each QuickWindow callback may access this handle until it returns. Neither callback may retain the handle or give another thread access to it.

**C++ equivalent:** `GLFW_QUICK_APP`

### HORAPPLIB_GLFW_QUICK_RUN

The QuickWindow body. Runs at most once on a dedicated caller worker after the surface and renderer are ready, independently of the first frame and window visibility. Zero leaves the app running until close; a nonzero return requests orderly exit with that code if no explicit code has already been selected. The callback must return normally and should cooperate with close requests.

```c
typedef CATALYST_INT (*HORAPPLIB_GLFW_QUICK_RUN)(HORAPPLIB_GLFW_QUICK_APP* app, void* context);
```

**C++ equivalent:** `GLFW_QUICK_RUN`

### HORAPPLIB_GLFW_QUICK_FIRST_FRAME

Runs on the render worker once after the first successful presentation and a successful show on the owner thread. Horizon waits for that show before rendering another frame when this callback is configured. No Horizon monitor or macOS drawable gate is held during the callback. Use the QuickWindow accessors, not raw window or OpenGL operations, and return normally so rendering and teardown can continue.

```c
typedef void (*HORAPPLIB_GLFW_QUICK_FIRST_FRAME)(HORAPPLIB_GLFW_QUICK_APP* app, void* context);
```

**C++ equivalent:** `GLFW_QUICK_FIRST_FRAME`

## Function Details

### horapp_role_table_init

Initializes an empty table. Supply writable table storage and `capacity` writable entries that remain alive during use. For zero capacity the entries pointer may be null. No allocation or implementation ownership is acquired.

```c
void horapp_role_table_init(HORAPPLIB_ROLE_TABLE* table, HORAPPLIB_ROLE_ENTRY* entries, CATALYST_NUINT capacity);
```

**C++ equivalent:** `app_role_table_init`

### horapp_role_register

Registers the implementation under the given role and ID. All numeric values, including zero, are valid identifiers. An identical existing entry is a successful no-op; a different implementation under the same role and ID is rejected. Failure leaves the table unchanged. The implementation pointer must be non-null and is borrowed; neither registration nor lookup calls it. Both capacity and collisions are checked before writing.

```c
CATALYST_RESULT horapp_role_register(HORAPPLIB_ROLE_TABLE* table, CATALYST_BYTE role, CATALYST_NUINT id, const void* implementation);
```

**Context:** `0x0E`.

| Result | Meaning |
| --- | --- |
| `0x000E0000` | Registered |
| `0x010E0100` | Same registration already present |
| `0x820E0200` | Conflicting implementation for the same role and ID |
| `0x900E0300` | No room for a new entry |

**C++ equivalent:** `app_role_register`

### horapp_role_lookup

Scans for the exact ID in that role first, irrespective of registration or fallback order. If absent, checks the supplied fallback IDs in order for the same role; no cross-role or implicit fallback occurs. Returns null for ordinary absence. `fallbacks` may be null only when `fallback_count` is zero.

```c
const void* horapp_role_lookup(const HORAPPLIB_ROLE_TABLE* table, CATALYST_BYTE role, CATALYST_NUINT exact, const CATALYST_NUINT* fallbacks, CATALYST_NUINT fallback_count);
```

**C++ equivalent:** `app_role_lookup`

### horapp_headless_run

Captures the calling thread as the owner, creates a fixed-capacity Core FIFO dispatcher, starts the required app body on a different thread, and services owner work until exit or failure. No window, surface, renderer, or graphical system is required. `capacity` counts running and pending dispatch records; inline invocations on the owner need no record. The result reports infrastructure, while the required writable `exit_code` is initialized to zero and receives the first selected application code. The host closes admission, cancels pending work, and waits for the body and any running owner work before release. Do not retain the host or permit submissions to continue past the body's return. If a join fails the host waits for the body to return before relinquishing caller storage and retains native resources it cannot safely free.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
CATALYST_RESULT horapp_headless_run(CATALYST_NUINT capacity, HORAPPLIB_HEADLESS_RUN run, void* context, CATALYST_INT* exit_code);
```

**Context:** `0x0F`. Ties retain the first observed result of that severity, including cleanup. Dependency failures preserve the applicable status and detail.

| Operation | Meaning |
| --- | --- |
| `0x00`, `0x01` | Completed; zero capacity (invalid argument index 0) |
| `0x02`–`0x06` | Allocate host, create monitor, capture process, capture owner, create dispatcher |
| `0x07`, `0x08` | Create and start the app worker |
| `0x09`, `0x0A` | Wait or poll on the owner |
| `0x0B`, `0x0C` | Join the worker; wait for callback return on join failure |
| `0x0D`–`0x12` | Free worker, dispatcher, owner, process, monitor, host |

**C++ equivalent:** `headless_run`

### horapp_headless_dispatch

Runs immediately on the owner, or submits from the app worker under Core's fixed capacity and FIFO ordering. `timeout` uses milliseconds; zero polls admission (and cancels a foreign-thread awaited invocation before it starts with no wait), and `CATALYST_NUINT_MAX` waits indefinitely. When awaited, success means the work finished; a running invocation may outlast the timeout but returns only once its borrowed arguments are no longer in use. Without waiting, success means accepted, not executed. Keep asynchronous work and arguments valid until completion or host return, and avoid passing the address of body-local storage to an asynchronous callback. After shutdown, admission fails and pending awaited work wakes with a cancellation instead of being called.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
CATALYST_RESULT horapp_headless_dispatch(HORAPPLIB_HEADLESS* host, HORAPPLIB_OWNER_WORK work, void* arguments, CATALYST_BOOL wait, CATALYST_NUINT timeout);
```

**Context:** `0x10`. Operation `0x00` reports execution or accepted work as specified by `wait`; operation `0x01` preserves Core's timeout, closed, cancellation, or other failure status and detail. Application work has no implicit Result; an awaited callback can write its own result to caller storage.

**C++ equivalent:** `headless_dispatch`

### horapp_headless_request_exit

Requests exit and stores the first requested code, including explicit zero. Closes admission and cancels pending work. A currently executing owner callback is allowed to finish. May be called from either the app body or an owner callback; later calls do not replace the selected code.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
void horapp_headless_request_exit(HORAPPLIB_HEADLESS* host, CATALYST_INT exit_code);
```

**C++ equivalent:** `headless_request_exit`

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

### horapp_run_composed

Runs the three supplied roles until close or failure. Each role table and its callbacks must be initialized and the exchanged handles compatible. The optional application body and first-frame hook share a caller context and may execute concurrently. Maintain storage until the call returns. `exit_code` is a required writable output, initialized to zero, independent of the operational Result. Called on the window owner; use the OS main thread where required. See Threaded Composition for failure and lifetime rules.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
CATALYST_RESULT horapp_run_composed(const HORAPPLIB_COMPOSITION* composition, HORAPPLIB_APP_RUN run, HORAPPLIB_APP_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code);
```

**C++ equivalent:** `app_run_composed`

**Context:** `0x05`. `0x00050000` means completion regardless of the application exit code. Operational failures preserve the selected status and detail bytes.

| Operation | Stage |
| --- | --- |
| `0x01`, `0x02`, `0x28` | Allocate host; create state monitor and optional native gate |
| `0x04`, `0x06` | Hidden window creation; connect surface |
| `0x07`–`0x09` | Capture process, create and start render worker |
| `0x0A`, `0x0C`, `0x0D` | Poll, show and wait on owner |
| `0x0E`, `0x2A`, `0x11`, `0x2B`, `0x14` | Bind, start renderer, frame, stop renderer, unbind |
| `0x12`, `0x13` | Wait for drawable or show; wait until next rendering opportunity |
| `0x23`–`0x27` | Create/start/join/safely wait for/free app worker |
| `0x15`, `0x16`, `0x22` | Join/free render worker; wait for borrowed state on join failure |
| `0x17`, `0x18`, `0x1A` | Free process; disconnect surface; close window |
| `0x1B`, `0x1C`, `0x29` | Free state monitor, storage and optional native gate |

### horapp_run_composed_with_dispatcher

Runs the same composed lifecycle while executing surface binding, renderer start, each frame or command, the first-frame hook, renderer stop, and unbinding on the owner of a borrowed Core dispatcher. Window callbacks, surface connect/disconnect, and the application body keep their existing thread roles. Horizon submits one bounded callback at a time, not an event loop; no Horizon monitor or native gate is held across submission. Native callbacks use the existing gate when requested by the composition. Do not synchronously await the Horizon window owner or body from these callbacks.

A dispatcher owned by another thread must remain open and actively serviced through return; Horizon never closes or frees it. If the calling window thread owns the dispatcher, Horizon polls it in the owner loop and while finishing shutdown. Do not enter the same-owner run recursively from a callback being polled by that dispatcher. Unrelated dispatcher tasks may run between Horizon callbacks; keep them finite, schedule fairly, and do not replace the active graphics binding or await a Horizon thread. If dispatch fails after binding and safe detachment cannot be confirmed, Horizon does not disconnect or destroy the borrowed native resources.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
CATALYST_RESULT horapp_run_composed_with_dispatcher(const HORAPPLIB_COMPOSITION* composition, struct CATTRLIB_DISPATCHER* graphics_dispatcher, HORAPPLIB_APP_RUN run, HORAPPLIB_APP_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code);
```

**Parameters:**  
`composition`: Borrowed initialized roles and compatible exchanged handles, as in `horapp_run_composed`.  
`graphics_dispatcher`: A caller-owned initialized Core dispatcher with live owner and storage through return. Null selects Horizon's normal dedicated renderer path.  
`run`: Optional application-body callback on a separate worker.  
`first_frame`: Optional one-shot callback on the selected graphics thread after a successful first presentation and window show.  
`context`: Borrowed shared callback data through return; callers synchronize concurrent use.  
`exit_code`: Writable output, initialized to zero, independent of the operational Result.

**C++ equivalent:** `app_run_composed_with_dispatcher`  
**Context:** `0x15`  
**Results:** Lifecycle failures use the same status and detail mapping as [horapp_run_composed](#horapp_run_composed), with context `0x15`.

| Result | Status | Operation | Detail |
| --- | --- | --- | --- |
| `0x00150000` | Success | Run completed. | — |
| `0xSS152CDD` | Core failure | Capture the window owner for comparison with the dispatcher owner. | Core detail. |
| `0xSS152DDD` | Core failure | Free the captured thread identity. | Core detail. |
| `0xSS152EDD` | Core failure | Poll the same-owner dispatcher before starting graphics. | Core detail. |
| `0xSS152FDD` | Core failure | Poll the same-owner dispatcher between window iterations. | Core detail. |
| `0xSS1530DD` | Core failure | Poll the same-owner dispatcher during shutdown. | Core detail. |
| `0xSS1531DD` | Core failure | Wait for graphics to finish during shutdown. | Core detail. |
| `0xSS1532DD` | Core failure | Dispatch context binding. | Core detail. |
| `0xSS1533DD` | Core failure | Dispatch renderer startup. | Core detail. |
| `0xSS1534DD` | Core failure | Dispatch a frame. | Core detail. |
| `0xSS1535DD` | Core failure | Dispatch the first-frame hook. | Core detail. |
| `0xSS1536DD` | Core failure | Dispatch an application renderer command. | Core detail. |
| `0xSS1537DD` | Core failure | Dispatch renderer stop. | Core detail. |
| `0xSS1538DD` | Core failure | Dispatch context detachment. | Core detail. |

### horapp_app_run_renderer_command

Runs a command synchronously from this application's `run` body, not from an owner, render-worker, first-frame, layer or diagnostic callback. The command must return normally; its context is borrowed until this call returns, including shutdown. The render worker either takes the command and completes it before the caller returns, or cancels a queued command when closing. Commands can run even for zero framebuffer extent; commands that draw must handle it. Results preserve a completed command's status and detail without turning its failure into a host lifecycle failure. Context `0x08`: renderer unavailable `0x01`, queued command interrupted `0x02`, monitor wait failure `0x03`, completed command `0x04`.

```c
CATALYST_RESULT horapp_app_run_renderer_command(HORAPPLIB_APP* app, HORAPPLIB_RENDER_COMMAND command, void* context);
```

**C++ equivalent:** `app_run_renderer_command`

### horapp_app_get_framebuffer_size

Copies the latest owner-observed drawable dimensions under Horizon synchronization. Both are zero before the first poll. Requires an active borrowed app and writable dimension outputs.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
void horapp_app_get_framebuffer_size(HORAPPLIB_APP* app, CATALYST_UINT* width, CATALYST_UINT* height);
```

**C++ equivalent:** `app_get_framebuffer_size`

### horapp_app_is_closing

Returns true once shutdown is requested or rendering has stopped. Requires an active borrowed app.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
CATALYST_BOOL horapp_app_is_closing(HORAPPLIB_APP* app);
```

**C++ equivalent:** `app_is_closing`

### horapp_app_request_exit

Requests orderly shutdown. First explicit exit code wins, including zero. Requires an active borrowed app.

<span data-heading-badge="HORAPPLIB_COMPOSITION_AVAILABLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_COMPOSITION_AVAILABLE to be 1"></span>

```c
void horapp_app_request_exit(HORAPPLIB_APP* app, CATALYST_INT exit_code);
```

**C++ equivalent:** `app_request_exit`

### horapp_glfw_opengl_adapter_create

Uses writable adapter and composition outputs. Only success or warning populates the outputs. The caller may replace a role in the returned table; GLFW window and surface handles are a Crystal GLFW/OpenGL window and a bound `CRYWNLIB_GLFW_OPENGL_CONTEXT`, respectively. A substituting renderer may wrap the provided renderer callbacks without accessing raw GLFW or GL. The table does not open a window until the composed run. Valid options, title and any layer/diagnostic storage must remain available through the last run; `layers` may be null only for count zero. Do not use one adapter in overlapping runs. Context `0x06`: success `0x00`, count overflow `0x01`, allocation `0x02`.

<span data-heading-badge="HORAPPLIB_GLFW_OPENGL" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_GLFW_OPENGL to be 1"></span>

```c
CATALYST_RESULT horapp_glfw_opengl_adapter_create(HORAPPLIB_GLFW_OPENGL_ADAPTER** adapter, HORAPPLIB_COMPOSITION* composition, const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, const LUMGLLIB_LAYER* layers, CATALYST_NUINT count, LUMGLLIB_LAYER_ERROR diagnostics, void* diagnostic_context);
```

**C++ equivalent:** `glfw_opengl_adapter_create`

### horapp_glfw_opengl_adapter_free

Use an initialized adapter only after all synchronous runs borrowing its roles have returned. No copied roles may be called after freeing their adapter. Context `0x07`: success `0x00`, underlying release problem `0x01`.

<span data-heading-badge="HORAPPLIB_GLFW_OPENGL" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_GLFW_OPENGL to be 1"></span>

```c
CATALYST_RESULT horapp_glfw_opengl_adapter_free(HORAPPLIB_GLFW_OPENGL_ADAPTER* adapter);
```

**C++ equivalent:** `glfw_opengl_adapter_free`

### horapp_glfw_opengl_run

Runs a GLFW/OpenGL window with a dedicated render worker. The caller owns GLFW window operations and pumps events; the worker owns the current OpenGL context, Lumen, VSync, and presentation. The owner shares framebuffer dimensions with the worker and shows the window only after the first successful presentation.

<span data-heading-badge="HORAPPLIB_GLFW_OPENGL" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_GLFW_OPENGL to be 1"></span>

```c
CATALYST_RESULT horapp_glfw_opengl_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options);
```

**Parameters:**\
`options`: Non-null pointer to options. The options and title storage must remain valid throughout the call. Call on the GLFW owner thread with a real display, never from a Crystal event callback. On macOS call on the OS main thread.

The worker waits while the framebuffer has no drawable size. The Lumen frame deadline guides short render waits without blocking owner-thread event delivery. VSync warnings do not stop rendering. A close request stops the worker without immediately destroying its native context; normally the worker detaches, the owner joins it, and the context loan, close subscription, window, and synchronization state are released.

If setup or rendering reports a failure, remaining forward work stops and Horizon releases resources when it can establish safe ownership. If a join or release fails, dependent state is retained rather than risking use after release. The returned diagnostic is the most severe observed; ties favor the owner result already recorded before the worker or later cleanup result is collected.

To build the entry, enable `CATALYST_HORIZON_BUILD_GLFW_OPENGL` and add the GLFW-enabled Crystal and OpenGL-enabled Lumen projects before Horizon. The resulting CMake target defines `HORAPPLIB_GLFW_OPENGL` for consumers. This entry supports Linux x64 and macOS arm64 with OpenGL-capable GLFW. The macOS lifecycle requires exclusive ownership of GLFW window and context activity for the duration of the call.

**Context:** `0x02`

| Result | Status | Operation | Detail |
| --- | --- | --- | --- |
| `0x00020000` | Success | Completed the GLFW/OpenGL app | — |
| `0xSS0201DD` | Selected dependency status | Allocate application state | Dependency detail |
| `0xSS0202DD` | Selected dependency status | Create the monitor | Dependency detail |
| `0xSS0203DD` | Selected dependency status | Initialize the logical window | Dependency detail |
| `0xSS0204DD` | Selected dependency status | Create the hidden GLFW/OpenGL window | Dependency detail |
| `0xSS0205DD` | Selected dependency status | Subscribe to close requests | Dependency detail |
| `0xSS0206DD` | Selected dependency status | Acquire the render context loan | Dependency detail |
| `0xSS0207DD` | Selected dependency status | Capture the process | Dependency detail |
| `0xSS0208DD` | Selected dependency status | Create the render worker | Dependency detail |
| `0xSS0209DD` | Selected dependency status | Start the render worker | Dependency detail |
| `0xSS020ADD` | Selected dependency status | Pump native events and owner work | Dependency detail |
| `0xSS020BDD` | Selected dependency status | Read the framebuffer dimensions | Dependency detail |
| `0xSS020CDD` | Selected dependency status | Show the window after first presentation | Dependency detail |
| `0xSS020DDD` | Selected dependency status | Wait on the owner dispatcher | Dependency detail |
| `0xSS020EDD` | Selected dependency status | Bind the worker context | Dependency detail |
| `0xSS020FDD` | Selected dependency status | Apply the VSync request | Dependency detail |
| `0xSS0210DD` | Selected dependency status | Configure the frame cap | Dependency detail |
| `0xSS0211DD` | Selected dependency status | Render and present a frame | Dependency detail |
| `0xSS0212DD` | Selected dependency status | Wait for drawable bounds or stop | Dependency detail |
| `0xSS0213DD` | Selected dependency status | Wait for the next frame or stop | Dependency detail |
| `0xSS0214DD` | Selected dependency status | Detach the worker context | Dependency detail |
| `0xSS0215DD` | Selected dependency status | Join the render worker | Dependency detail |
| `0xSS0216DD` | Selected dependency status | Free the render thread record | Dependency detail |
| `0xSS0217DD` | Selected dependency status | Free the captured process record | Dependency detail |
| `0xSS0218DD` | Selected dependency status | Release the context loan | Dependency detail |
| `0xSS0219DD` | Selected dependency status | Remove the close subscription | Dependency detail |
| `0xSS021ADD` | Selected dependency status | Release the window | Dependency detail |
| `0xSS021BDD` | Selected dependency status | Release the monitor | Dependency detail |
| `0xSS021CDD` | Selected dependency status | Release the application state | Dependency detail |
| `0xSS0228DD` | Selected dependency status | Create the serialized native drawable gate on macOS | Dependency detail |
| `0xSS0229DD` | Selected dependency status | Release the serialized native drawable gate on macOS | Dependency detail |

`SS` is the reported warning, error, or fatal status byte and `DD` is its detail byte.

**C++ equivalent:** `glfw_opengl_run`

### horapp_glfw_opengl_run_with_layers

Runs the same window lifecycle with a fixed list of render layers. Horizon registers layers on the render worker before its first frame and removes them in reverse order before detaching the context. Lumen draws registered layers in registration order and handles diagnostics for their results. A recoverable layer failure does not stop later layers or hide a successfully presented frame.

<span data-heading-badge="HORAPPLIB_GLFW_OPENGL" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires HORAPPLIB_GLFW_OPENGL to be 1"></span>

```c
CATALYST_RESULT horapp_glfw_opengl_run_with_layers(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, const LUMGLLIB_LAYER* layers, CATALYST_NUINT count, LUMGLLIB_LAYER_ERROR diagnostics, void* diagnostic_context);
```

**Parameters:**\
`options`: Same as [horapp_glfw_opengl_run](#horapp_glfw_opengl_run).\
`layers`: Borrowed read-only array of Lumen layers. May be null when `count` is zero. Every draw callback must be non-null; the array and its callback context storage must remain valid throughout the call.\
`count`: Number of elements in `layers`.\
`diagnostics`: Optional Lumen callback for layer reports, invoked synchronously on the render worker. A layer descriptor received by the callback is valid only during that callback.\
`diagnostic_context`: Passed unchanged to `diagnostics`; may be null if permitted by that callback.

Use Lumen's layer callback contracts for drawing and diagnostics. The callbacks may not recursively operate this application or switch the renderer's OpenGL context. On macOS a frame owns the serialized native drawable; layer and diagnostic callbacks must not synchronously wait for an owner-thread operation or call GLFW. Treat the startup list as immutable. There are no callbacks after this call returns. Individual errors remain available to `diagnostics`; the app returns a warning for partial frames unless a later operation reports a more severe result.

**Context:** `0x03`

| Result | Status | Operation | Detail |
| --- | --- | --- | --- |
| `0x00030000` | Success | Completed the GLFW/OpenGL app | — |
| `0xSS0301DD` | Selected dependency status | Allocate application state | Dependency detail |
| `0xSS0302DD` | Selected dependency status | Create the monitor | Dependency detail |
| `0xSS0303DD` | Selected dependency status | Initialize the logical window | Dependency detail |
| `0xSS0304DD` | Selected dependency status | Create the hidden GLFW/OpenGL window | Dependency detail |
| `0xSS0305DD` | Selected dependency status | Subscribe to close requests | Dependency detail |
| `0xSS0306DD` | Selected dependency status | Acquire the render context loan | Dependency detail |
| `0xSS0307DD` | Selected dependency status | Capture the process | Dependency detail |
| `0xSS0308DD` | Selected dependency status | Create the render worker | Dependency detail |
| `0xSS0309DD` | Selected dependency status | Start the render worker | Dependency detail |
| `0xSS030ADD` | Selected dependency status | Pump native events and owner work | Dependency detail |
| `0xSS030BDD` | Selected dependency status | Read the framebuffer dimensions | Dependency detail |
| `0xSS030CDD` | Selected dependency status | Show the window after first presentation | Dependency detail |
| `0xSS030DDD` | Selected dependency status | Wait on the owner dispatcher | Dependency detail |
| `0xSS030EDD` | Selected dependency status | Bind the worker context | Dependency detail |
| `0xSS030FDD` | Selected dependency status | Apply the VSync request | Dependency detail |
| `0xSS0310DD` | Selected dependency status | Configure the frame cap | Dependency detail |
| `0xSS0311DD` | Selected dependency status | Render and present a frame | Dependency detail |
| `0xSS0312DD` | Selected dependency status | Wait for drawable bounds or stop | Dependency detail |
| `0xSS0313DD` | Selected dependency status | Wait for the next frame or stop | Dependency detail |
| `0xSS0314DD` | Selected dependency status | Detach the worker context | Dependency detail |
| `0xSS0315DD` | Selected dependency status | Join the render worker | Dependency detail |
| `0xSS0316DD` | Selected dependency status | Free the render thread record | Dependency detail |
| `0xSS0317DD` | Selected dependency status | Free the captured process record | Dependency detail |
| `0xSS0318DD` | Selected dependency status | Release the context loan | Dependency detail |
| `0xSS0319DD` | Selected dependency status | Remove the close subscription | Dependency detail |
| `0xSS031ADD` | Selected dependency status | Release the window | Dependency detail |
| `0xSS031BDD` | Selected dependency status | Release the monitor | Dependency detail |
| `0xSS031CDD` | Selected dependency status | Release the application state | Dependency detail |
| `0x90031D00` | Buffer overflow | Check startup registry capacity | — |
| `0xSS031EDD` | Selected dependency status | Allocate registry storage | Dependency detail |
| `0xSS031FDD` | Selected dependency status | Register a startup layer | Dependency detail |
| `0xC1032000` | Fatal invariant violation | Remove a registered layer | — |
| `0xSS0321DD` | Selected dependency status | Release registry storage | Dependency detail |
| `0xSS0322DD` | Selected dependency status | Wait until callbacks stop after a failed join | Dependency detail |
| `0xSS0328DD` | Selected dependency status | Create the serialized native drawable gate on macOS | Dependency detail |
| `0xSS0329DD` | Selected dependency status | Release the serialized native drawable gate on macOS | Dependency detail |

`SS` and `DD` carry the same meaning as in [horapp_glfw_opengl_run](#horapp_glfw_opengl_run).

**C++ equivalent:** `glfw_opengl_run_with_layers`

### horapp_glfw_opengl_quick_run

Runs QuickWindow with an optional caller body. The window owner continues processing native events and shows the window after its first successful presentation. The renderer stays on the render worker, and no Horizon lock is held while the caller body executes. Horizon waits for the caller body and renderer before releasing borrowed resources. On macOS the caller body runs outside the native drawable gate.

```c
CATALYST_RESULT horapp_glfw_opengl_quick_run(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, HORAPPLIB_GLFW_QUICK_RUN run, void* context, CATALYST_INT* exit_code);
```

**Parameters:**\
`options`: Same as [horapp_glfw_opengl_run](#horapp_glfw_opengl_run).\
`run`: Optional callback. A null callback gives the ordinary wait-for-close behavior. Startup or early closure may prevent the callback from running.\
`context`: Passed unchanged to the callback; may be null if the callback permits it. The caller must keep any referenced storage valid through this call.\
`exit_code`: Non-null output. Initialized to zero before setup, and replaced by the selected application exit code, if any. The output remains defined even when infrastructure reports a warning or failure.

An application exit code is independent of the infrastructure Result. For example, a callback may return a nonzero code even when Horizon sets up and tears down the application successfully.

**Context:** `0x04`

| Result | Status | Operation | Detail |
| --- | --- | --- | --- |
| `0x00040000` | Success | Completed the GLFW/OpenGL app | — |
| `0xSS0401DD` | Selected dependency status | Allocate application state | Dependency detail |
| `0xSS0402DD` | Selected dependency status | Create the monitor | Dependency detail |
| `0xSS0403DD` | Selected dependency status | Initialize the logical window | Dependency detail |
| `0xSS0404DD` | Selected dependency status | Create the hidden GLFW/OpenGL window | Dependency detail |
| `0xSS0405DD` | Selected dependency status | Subscribe to close requests | Dependency detail |
| `0xSS0406DD` | Selected dependency status | Acquire the render context loan | Dependency detail |
| `0xSS0407DD` | Selected dependency status | Capture the process | Dependency detail |
| `0xSS0408DD` | Selected dependency status | Create the render worker | Dependency detail |
| `0xSS0409DD` | Selected dependency status | Start the render worker | Dependency detail |
| `0xSS040ADD` | Selected dependency status | Pump native events and owner work | Dependency detail |
| `0xSS040BDD` | Selected dependency status | Read the framebuffer dimensions | Dependency detail |
| `0xSS040CDD` | Selected dependency status | Show the window after first presentation | Dependency detail |
| `0xSS040DDD` | Selected dependency status | Wait on the owner dispatcher | Dependency detail |
| `0xSS040EDD` | Selected dependency status | Bind the worker context | Dependency detail |
| `0xSS040FDD` | Selected dependency status | Apply the VSync request | Dependency detail |
| `0xSS0410DD` | Selected dependency status | Configure the frame cap | Dependency detail |
| `0xSS0411DD` | Selected dependency status | Render and present a frame | Dependency detail |
| `0xSS0412DD` | Selected dependency status | Wait for drawable bounds or stop | Dependency detail |
| `0xSS0413DD` | Selected dependency status | Wait for the next frame or stop | Dependency detail |
| `0xSS0414DD` | Selected dependency status | Detach the worker context | Dependency detail |
| `0xSS0415DD` | Selected dependency status | Join the render worker | Dependency detail |
| `0xSS0416DD` | Selected dependency status | Free the render thread record | Dependency detail |
| `0xSS0417DD` | Selected dependency status | Free the captured process record | Dependency detail |
| `0xSS0418DD` | Selected dependency status | Release the context loan | Dependency detail |
| `0xSS0419DD` | Selected dependency status | Remove the close subscription | Dependency detail |
| `0xSS041ADD` | Selected dependency status | Release the window | Dependency detail |
| `0xSS041BDD` | Selected dependency status | Release the monitor | Dependency detail |
| `0xSS041CDD` | Selected dependency status | Release the application state | Dependency detail |
| `0xSS0423DD` | Selected dependency status | Create the caller worker | Dependency detail |
| `0xSS0424DD` | Selected dependency status | Start the caller worker | Dependency detail |
| `0xSS0425DD` | Selected dependency status | Join the caller worker | Dependency detail |
| `0xSS0426DD` | Selected dependency status | Wait for the caller callback after a failed join | Dependency detail |
| `0xSS0427DD` | Selected dependency status | Free the caller worker record | Dependency detail |
| `0xSS0428DD` | Selected dependency status | Create the serialized native drawable gate on macOS | Dependency detail |
| `0xSS0429DD` | Selected dependency status | Release the serialized native drawable gate on macOS | Dependency detail |

`SS` and `DD` carry the same meaning as in [horapp_glfw_opengl_run](#horapp_glfw_opengl_run).

**C++ equivalent:** `glfw_opengl_quick_run`

### horapp_glfw_opengl_quick_run_with_first_frame

Runs [QuickWindow](#horapp_glfw_opengl_quick_run) with an optional one-shot first-frame callback. A failed presentation, a failed show, or closure before the window is shown does not invoke the callback. Later redraws and resizes do not invoke it again. The application body and first-frame callback can run concurrently and have no fixed ordering relative to each other. The caller synchronizes access to any mutable state shared by the callbacks.

```c
CATALYST_RESULT horapp_glfw_opengl_quick_run_with_first_frame(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, HORAPPLIB_GLFW_QUICK_RUN run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code);
```

**Parameters:**
- **options:** As for [horapp_glfw_opengl_quick_run](#horapp_glfw_opengl_quick_run).
- **run:** Optional application body.
- **first_frame:** Optional render-worker callback.
- **context:** Shared caller context passed unchanged to both callbacks; keep referenced storage valid through this call.
- **exit_code:** Non-null output for the application code, initialized to zero; either callback may request an exit.

**Context:** `0x04`  
**Results:** As for [horapp_glfw_opengl_quick_run](#horapp_glfw_opengl_quick_run).  
**C++ equivalent:** `glfw_opengl_quick_run_with_first_frame`

### horapp_glfw_opengl_quick_run_with_renderer_controls

Runs QuickWindow with the same body, first-frame, and exit semantics, and reserves a fixed capacity for live layers. `layer_capacity` is in layers; zero does not allocate layer storage. Each layer is registered in order by the body. Context `0x0D` follows the same operation table as the other GLFW QuickWindow entries.

```c
CATALYST_RESULT horapp_glfw_opengl_quick_run_with_renderer_controls(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, CATALYST_NUINT layer_capacity, HORAPPLIB_GLFW_QUICK_RUN run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code);
```

**C++ equivalent:** `glfw_opengl_quick_run_with_renderer_controls`

### horapp_glfw_opengl_quick_run_on_demand

Runs QuickWindow with fixed live-layer capacity and no continuous frame loop. A nonzero startup framebuffer, a new attached target, and subsequent drawable framebuffer changes request a frame. Size changes can coalesce before a frame begins. The render worker waits when idle; the owner continues pumping window events. The body can render explicitly with [horapp_glfw_quick_render](#horapp_glfw_quick_render). Requested frames bypass the frame-rate cap and retain the VSync option. Existing runners and the meaning of a zero frame-rate cap are unchanged.

```c
CATALYST_RESULT horapp_glfw_opengl_quick_run_on_demand(const HORAPPLIB_GLFW_OPENGL_OPTIONS* options, CATALYST_NUINT layer_capacity, HORAPPLIB_GLFW_QUICK_RUN run, HORAPPLIB_GLFW_QUICK_FIRST_FRAME first_frame, void* context, CATALYST_INT* exit_code);
```

**Parameters:**  
`options`: The borrowed window, clear-color, and VSync options.  
`layer_capacity`: The number of dynamic layer slots; zero disables layer storage.  
`run`: Optional app-body callback on the application worker.  
`first_frame`: Optional one-shot callback on the render worker after the primary shows.  
`context`: Borrowed user data for both callbacks through shutdown.  
`exit_code`: Required output for the application exit code.
**Context:** `0x12`  
**Results:** As for [horapp_glfw_opengl_quick_run_with_renderer_controls](#horapp_glfw_opengl_quick_run_with_renderer_controls).  
**C++ equivalent:** `glfw_opengl_quick_run_on_demand`

### horapp_glfw_quick_register_layer

Use only in the QuickWindow body. Copies the layer record and borrows its context until successful removal or the end of the run. Registering the same callback and context again is a successful no-op; registering a new layer beyond reserved capacity fails without changing the order. Context `0x09` forwards the [render command operation](#horapp_app_run_renderer_command), status and detail.

```c
CATALYST_RESULT horapp_glfw_quick_register_layer(HORAPPLIB_GLFW_QUICK_APP* app, const LUMGLLIB_LAYER* layer);
```

**C++ equivalent:** `glfw_quick_register_layer`

### horapp_glfw_quick_unregister_layer

Use only in the QuickWindow body. `removed` is required, and is set false when the layer is absent or the command does not remove it. After successful removal, no later frame uses that registration. Context `0x0A` forwards the [render command operation](#horapp_app_run_renderer_command), status and detail.

```c
CATALYST_RESULT horapp_glfw_quick_unregister_layer(HORAPPLIB_GLFW_QUICK_APP* app, const LUMGLLIB_LAYER* layer, CATALYST_BOOL* removed);
```

**C++ equivalent:** `glfw_quick_unregister_layer`

### horapp_glfw_quick_render

Use only in the QuickWindow body. Runs normal layer rendering and presents immediately without waiting for the software cap or changing it. Context `0x0B` forwards the [render command operation](#horapp_app_run_renderer_command), status and detail.

```c
CATALYST_RESULT horapp_glfw_quick_render(HORAPPLIB_GLFW_QUICK_APP* app);
```

**C++ equivalent:** `glfw_quick_render`

### horapp_glfw_quick_clear

Use only in the QuickWindow body. Clears color and optionally depth, without drawing layers, and immediately presents this clear. It does not replace the background color used by subsequent continuous frames. Context `0x0C` forwards the [render command operation](#horapp_app_run_renderer_command), status and detail.

```c
CATALYST_RESULT horapp_glfw_quick_clear(HORAPPLIB_GLFW_QUICK_APP* app, LUMRDLIB_PIXEL color, CATALYST_BOOL depth);
```

**C++ equivalent:** `glfw_quick_clear`

### horapp_glfw_quick_set_target

```c
CATALYST_RESULT horapp_glfw_quick_set_target(HORAPPLIB_GLFW_QUICK_APP* app, const struct CRYWNLIB_WINDOW* window);
```

Synchronously replaces or detaches the renderer's target. Requests run after the primary window's first successful show. Horizon acquires and releases context loans on the window's owner and switches bindings on the renderer worker. The renderer keeps registered layers and requested VSync; switching resets target-local framebuffer and first-presentation tracking. The QuickWindow first-frame notification still refers only to initial presentation and show. Rendering before replacing a detached target is a no-op.

**Parameters:**  
`app`: QuickWindow application borrowed by its active app-body callback. Call only from that body, never from a window, first-frame, layer, or renderer callback.  
`window`: Null to detach, the primary window from `horapp_glfw_quick_get_window` to restore it, or a created, OpenGL-capable GLFW window under the same window owner. An alternate window remains caller-owned. Keep it and resources needed by its rendering callbacks alive until replacement or detach succeeds, or the run finishes after interruption. End the loan before closing or freeing the window. Horizon never shows, closes, or frees an alternate window.

**C++ equivalent:** `glfw_quick_set_target`  
**Context:** `0x0E`  
**Results:**

| Result | Status | Operation | Detail |
| --- | --- | --- | --- |
| `0x000E0500` | Success | Activated the new target or detached, then released the previous alternate loan. | — |
| `0x010E0400` | Success, no operation | The requested target was already active, including a repeated detach. | — |
| `0xSS0E01DD` | Owner dispatch, framebuffer or loan failure | Preparing the replacement. Existing target remains selected. | Applicable dependency detail. |
| `0xSS0E02DD` | Renderer dispatch, binding or surface failure | Switching the surface. A failed candidate binding or installation restores the old binding; if restoration fails, Horizon requests shutdown. | Applicable dependency detail. |
| `0xSS0E03DD` | Owner dispatch or loan failure | Retiring an alternate loan. Horizon retains it for cleanup and requests shutdown if the target had been changed. | Applicable dependency detail. |

### horapp_glfw_quick_set_average_timing

Sets optional average frame timing on the active renderer. Only the QuickWindow body may call this function. Timing defaults to disabled. Enabling after a disable starts a fresh interval. No frame is requested by changing this setting.

<span data-heading-badge="CATALYST_SUPPORTS_DOUBLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires CATALYST_SUPPORTS_DOUBLE to be 1"></span>

```c
CATALYST_RESULT horapp_glfw_quick_set_average_timing(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_BOOL enabled);
```

**Parameters:** 
- `app`: The live QuickWindow application borrowed by its body.
- `enabled`: Whether the renderer should collect the optional timing.  
**Context:** `0x13`  
**Results:** Forwards the outcome and operation of [horapp_app_run_renderer_command](#horapp_app_run_renderer_command).  
**C++ equivalent:** `glfw_quick_set_average_timing`

### horapp_glfw_quick_get_average_timing

Reads the renderer’s average frame duration as fractional clock ticks. Only the QuickWindow body may call this function. Before a complete interval, when timing is disabled, or if dispatch fails, both outputs are zero. A positive frequency denotes a valid duration, including zero elapsed ticks. Target replacement resets the interval.

<span data-heading-badge="CATALYST_SUPPORTS_DOUBLE" data-heading-badge-background="#b4232c" data-heading-badge-color="#ffffff" title="Requires CATALYST_SUPPORTS_DOUBLE to be 1"></span>

```c
CATALYST_RESULT horapp_glfw_quick_get_average_timing(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_DOUBLE* average_ticks, CATALYST_ULONG* frequency);
```

**Parameters:** 
- `app`: The live QuickWindow application borrowed by its body.
- `average_ticks`: Output for the average elapsed ticks.
- `frequency`: Output for clock ticks per second.  
**Context:** `0x14`  
**Results:** Forwards the outcome and operation of [horapp_app_run_renderer_command](#horapp_app_run_renderer_command).  
**C++ equivalent:** `glfw_quick_get_average_timing`

### horapp_glfw_quick_get_window

Returns the primary Crystal window reference valid during a QuickWindow callback, even while another render target is selected. Use it only for identity or passive calls explicitly documented to be thread-safe. Do not dispatch window operations, wait for native closure, destroy the window, or take ownership. Horizon owns the native window until the callback ends.

```c
const struct CRYWNLIB_WINDOW* horapp_glfw_quick_get_window(const HORAPPLIB_GLFW_QUICK_APP* app);
```

**Parameters:**\
`app`: Non-null borrowed QuickWindow handle.

**Returns:** Non-null borrowed window. It may be hidden or stopping.

### horapp_glfw_quick_get_framebuffer_size

Copies the current render target's framebuffer width and height as observed by the owner thread. A non-drawable framebuffer may have a zero dimension; detached targets report two zero dimensions.

```c
void horapp_glfw_quick_get_framebuffer_size(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_UINT* width, CATALYST_UINT* height);
```

**Parameters:**\
`app`: Non-null borrowed QuickWindow handle.\
`width`: Non-null writable width output in framebuffer pixels.\
`height`: Non-null writable height output in framebuffer pixels, distinct from `width`.

### horapp_glfw_quick_set_clear_color

Updates the renderer's clear color without borrowing or switching the raw OpenGL context. A frame already underway can still use the prior color.

```c
void horapp_glfw_quick_set_clear_color(HORAPPLIB_GLFW_QUICK_APP* app, LUMRDLIB_PIXEL color);
```

**Parameters:**\
`app`: Non-null borrowed QuickWindow handle.\
`color`: New clear color in Lumen RGBA byte channels.

### horapp_glfw_quick_is_closing

Reports whether the application is stopping. Use it to cooperate with user close requests, explicitly requested exit, or a failed renderer.

```c
CATALYST_BOOL horapp_glfw_quick_is_closing(HORAPPLIB_GLFW_QUICK_APP* app);
```

**Parameters:**\
`app`: Non-null borrowed QuickWindow handle.

**Returns:** `CATALYST_TRUE` if the application is stopping; otherwise `CATALYST_FALSE`.

### horapp_glfw_quick_request_exit

Requests orderly exit, including for a zero code. The first explicit request or nonzero application-body return sets the application exit code. The callback still needs to return before resource teardown can finish.

```c
void horapp_glfw_quick_request_exit(HORAPPLIB_GLFW_QUICK_APP* app, CATALYST_INT exit_code);
```

**Parameters:**\
`app`: Non-null borrowed QuickWindow handle.\
`exit_code`: Application code to preserve if no code has been selected.
