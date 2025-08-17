#pragma once

#include "mochi/config.h"
#include "mochi/defs.h"

#if defined(__cplusplus)
extern "C" {
#endif

#pragma region Definitions

typedef uint8_t mochi_bool;
#define MOCHI_TRUE ((mochi_bool)1)
#define MOCHI_FALSE ((mochi_bool)0)

#pragma endregion

#pragma region Core API

#define MOCHI_CORE_API_VERSION 1

/**
 * API printf function.
 * @param fmt The format string to print.
 * @param ... The arguments to pass to the formatter.
 */
typedef void (*mochi_printf_func)(const char *fmt, ...);

/**
 * API printf with argument list function.
 * @param fmt The format string to print.
 * @param args The argument list to pass to the formatter.
 */
typedef void (*mochi_vprintf_func)(const char *fmt, va_list args);

/**
 * Throws a fatal error.
 * @param fmt Error format specifier.
 * @param ... Error string arguments.
 */
typedef void (*mochi_error_func)(const char *fmt, ...);

/**
 * API for core mochi routines.
 */
typedef struct {
    /** Must always be the first field in the struct! */
    uint32_t version;

    mochi_printf_func printf;
    mochi_vprintf_func vprintf;
    mochi_error_func fatalError;
} mochi_api_core;

#pragma endregion

#pragma region Interface

/** Version of the API we compiled with. */
#define MOCHI_API_VERSION 1

/**
 * Structure passed to game's mochi_init function.
 * Contains pointers to the
 */
typedef struct {
    /** Must always be the first field in the struct! */
    uint32_t version;

    /** Core API */
    const mochi_api_core* core;
} mochi_api;

#pragma endregion

#if defined(__cplusplus)
}
#endif