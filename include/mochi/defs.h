#pragma once

#include "mochi/config.h"

// Conditionally include the C and C++ versions.
#if !defined(__cplusplus)
#include <cstdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#else
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#endif

/**
 * Macro to disable all copying of a C++ class.
 * Add at the very top of the C++ class definition.
 * @param clazz The name of the class this is defined within.
 */
#define DELETE_CLASS_COPY(clazz) \
    public: \
    clazz(const clazz&) = delete; \
    clazz(clazz&&) = delete; \
    clazz& operator=(const clazz&) = delete; \
    clazz& operator=(clazz&&) = delete; \
    private:
