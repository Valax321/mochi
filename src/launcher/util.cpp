#include "util.hpp"

#if defined(_WIN32)
constexpr auto PATH_SEPARATOR = '\\';
constexpr auto FOREIGN_PATH_SEPARATOR = '/';
#else
constexpr auto PATH_SEPARATOR = '/';
constexpr auto FOREIGN_PATH_SEPARATOR = '\\';
#endif

namespace mochi::path {

eastl::string join(const std::initializer_list<eastl::string_view> segments)
{
    eastl::string destBuffer{};
    destBuffer.reserve(1024); // Ensure a reasonable amount of slack space to avoid reallocating later
    for (auto s : segments)
    {
        for (const auto c : s)
        {
            if (c == FOREIGN_PATH_SEPARATOR)
                destBuffer += PATH_SEPARATOR;
            else
                destBuffer += c;
        }

        if (!destBuffer.empty() && destBuffer[destBuffer.size() - 1] != PATH_SEPARATOR)
            destBuffer += PATH_SEPARATOR;
    }

    // We always end up adding an extra / even to files, so remove it here.
    // Directory paths will not be assuming we end with a slash in other code.
    if (!destBuffer.empty())
    {
        destBuffer.erase(destBuffer.size() - 1);
    }

    return destBuffer;
}

eastl::string join(const eastl::span<eastl::string_view>& segments)
{
    eastl::string destBuffer{};
    destBuffer.reserve(1024); // Ensure a reasonable amount of slack space to avoid reallocating later
    for (auto s : segments)
    {
        for (const auto c : s)
        {
            if (c == FOREIGN_PATH_SEPARATOR)
                destBuffer += PATH_SEPARATOR;
            else
                destBuffer += c;
        }

        if (!destBuffer.empty() && destBuffer[destBuffer.size() - 1] != PATH_SEPARATOR)
            destBuffer += PATH_SEPARATOR;
    }

    // We always end up adding an extra / even to files, so remove it here.
    // Directory paths will not be assuming we end with a slash in other code.
    if (!destBuffer.empty())
    {
        destBuffer.erase(destBuffer.size() - 1);
    }

    return destBuffer;
}

}

namespace mochi::cmdline {

bool hasParam(const eastl::span<eastl::string>& params, const eastl::string_view checkParam, size_t& outIndex) {
    for (size_t i = 0; i < params.size(); ++i) {
        if (const auto& p = params[i]; p.substr(1) == checkParam) {
            outIndex = i;
            return true;
        }
    }

    return false;
}

bool hasParam(const eastl::span<eastl::string>& params, const eastl::string_view checkParam) {
    size_t unused{};
    return hasParam(params, checkParam, unused);
}

}

eastl::string mochi::stringFormat(const char* fmt, ...) {
    va_list ap;
    eastl::string s{};
    va_start(ap, fmt);
    s.append_sprintf_va_list(fmt, ap);
    va_end(ap);
    return s;
}
