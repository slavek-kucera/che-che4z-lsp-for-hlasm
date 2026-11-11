/*
 * Copyright (c) 2024 Broadcom.
 * The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.
 *
 * This program and the accompanying materials are made
 * available under the terms of the Eclipse Public License 2.0
 * which is available at https://www.eclipse.org/legal/epl-2.0/
 *
 * SPDX-License-Identifier: EPL-2.0
 *
 * Contributors:
 *   Broadcom, Inc. - initial API and implementation
 */

#ifndef HLASMPLUGIN_PARSERLIBRARY_LEXING_STRING_WITH_NEWLINES_H
#define HLASMPLUGIN_PARSERLIBRARY_LEXING_STRING_WITH_NEWLINES_H

#include <cassert>
#include <cstddef>
#include <string>
#include <string_view>

namespace hlasm_plugin::parser_library::lexing {

struct u8string_with_newlines
{
    // Encoded EOL marker followed by the next line's zero-based source column.
    static constexpr char8_t EOL = static_cast<char8_t>(0xff);

    std::string text;

    u8string_with_newlines() = default;
    explicit u8string_with_newlines(std::string t)
        : text(std::move(t))
    {}

    void append_newline(size_t next_line_column)
    {
        assert(next_line_column <= 0xff);
        text.push_back(static_cast<char>(EOL));
        text.push_back(static_cast<char>(next_line_column));
    }
};

struct u8string_view_with_newlines
{
    static constexpr char8_t EOL = u8string_with_newlines::EOL;

    std::string_view text;

    explicit constexpr u8string_view_with_newlines(u8string_with_newlines&& t)
        : text(t.text)
    {}
    constexpr u8string_view_with_newlines(const u8string_with_newlines& t)
        : text(t.text)
    {}
    explicit constexpr u8string_view_with_newlines(std::string_view t)
        : text(t)
    {}
};
} // namespace hlasm_plugin::parser_library::lexing

#endif
