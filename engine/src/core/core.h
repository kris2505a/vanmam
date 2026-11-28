#pragma once

// IWYU pragma: begin_exports
#include "core/api.h"
#include "core/types/types.h"
#include "core/types/result.h"
#include "core/types/error.h"
#include "core/event/event.h"
#include "core/event/dispatcher.h"
#include "core/input/input_code.h"
#include "core/logger/log.h"
// IWYU pragma: end_exports

#ifdef VM_DEBUG 
    #define VM_ASSERT(x) if (!(x)) __debugbreak();
#else
    #define VM_ASSERT(x)
#endif