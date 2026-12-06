#include "horapplib.h"
#include "catalyst.hpp"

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
        *selected = RESULT(step->status, HORAPP_CONTEXT_RUN, operation, step->detail);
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
