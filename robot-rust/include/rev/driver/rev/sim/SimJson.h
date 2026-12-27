/*
 * Copyright (c) 2026 REV Robotics
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of REV Robotics nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#pragma once

#include <string>
#include <string_view>

#include <wpi/util/json.hpp>

namespace rev::sim::json {

using Json = wpi::util::json;

/// The member `key` of `obj` if it is a number, else `def`. Reading saved
/// state never fails: a missing or mistyped field falls back to its default.
inline double Number(const Json& obj, std::string_view key, double def) {
    if (!obj.is_object()) return def;
    const Json* value = obj.lookup(key);
    if (value == nullptr) return def;
    if (value->is_number()) return value->get_number();
    return def;
}

inline bool Bool(const Json& obj, std::string_view key, bool def) {
    if (!obj.is_object()) return def;
    const Json* value = obj.lookup(key);
    return (value != nullptr && value->is_bool()) ? value->get_bool() : def;
}

inline std::string String(const Json& obj, std::string_view key,
                          std::string def) {
    if (!obj.is_object()) return def;
    const Json* value = obj.lookup(key);
    return (value != nullptr && value->is_string()) ? value->get_string() : def;
}

/// The member `key` of `obj`, of any type, or null if `obj` has none.
inline const Json* Member(const Json& obj, std::string_view key) {
    return obj.is_object() ? obj.lookup(key) : nullptr;
}

/// An empty object, to fill with operator[].
inline Json Object() { return Json(Json::object_t{}); }

/// An empty array, to fill with emplace_back().
inline Json Array() { return Json(Json::array_t{}); }

}  // namespace rev::sim::json
