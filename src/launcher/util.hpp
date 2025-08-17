//
// Created by audrey on 8/17/25.
//

#pragma once

#include "mochi/defs.h"

#include "EASTL/string.h"
#include "EASTL/initializer_list.h"
#include "EASTL/span.h"
#include "EASTL/vector.h"

namespace mochi {
    eastl::string stringFormat(const char* fmt, ...);
}

namespace mochi::path {

/**
 * Joins the provided path segments into a proper file path.
 * @param segments The segments to join.
 * @return The joined string.
 */
eastl::string join(std::initializer_list<eastl::string_view> segments);

/**
 * Joins the provided path segments into a proper file path.
 * @param segments The segments to join.
 * @return The joined string.
 */
eastl::string join(const eastl::span<eastl::string_view>& segments);

}

namespace mochi::cmdline {

/**
 * Checks whether the given commandline options contain the given parameter.
 * @param params List of parameters to check.
 * @param checkParam The parameter to check for.
 * @param outIndex Returns the index the parameter was found at.
 * @return True if found, otherwise false.
 */
bool hasParam(const eastl::span<eastl::string>& params, eastl::string_view checkParam, size_t& outIndex);

bool hasParam(const eastl::span<eastl::string>& params, eastl::string_view checkParam);

}