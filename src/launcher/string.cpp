#include <cstdio>

/** This is used implicitly by EASTL string printf functions. */
int Vsnprintf8(char* buffer, const size_t size, const char* fmt, va_list ap)
{
    return std::vsnprintf(buffer, size, fmt, ap);
}
