#ifndef HORAPPLIB_HPP
#define HORAPPLIB_HPP

#include "catalyst.hpp"
#include "horapplib.h"

namespace catalyst {
    typedef ::HORAPPLIB_STEP APP_STEP;
    typedef ::HORAPPLIB_LIFECYCLE APP_LIFECYCLE;

    inline RESULT app_run(const APP_LIFECYCLE* lifecycle, void* context) {
        return ::horapp_run(lifecycle, context);
    }
}

#endif
