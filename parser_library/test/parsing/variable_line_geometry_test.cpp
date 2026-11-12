/*
 * Copyright (c) 2026 Broadcom.
 * The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.
 *
 * This program and the accompanying materials are made
 * available under the terms of the Eclipse Public License 2.0
 * which is available at https://www.eclipse.org/legal/epl-2.0/
 *
 * SPDX-License-Identifier: EPL-2.0
 */

#include <array>
#include <vector>

#include "gtest/gtest.h"

#include "context/hlasm_context.h"
#include "parsing/parser_impl.h"
#include "semantics/range_provider.h"
#include "semantics/source_line_layout.h"

using namespace hlasm_plugin::parser_library;

TEST(variable_line_geometry, parser_highlights_follow_encoded_columns)
{
    context::hlasm_context ctx;
    parsing::parser_holder h(ctx, nullptr);

    lexing::u8string_with_newlines input;
    input.text = "'A";
    input.append_newline(5);
    input.text.push_back('B');
    input.append_newline(255);
    input.text.append("C'");
    h.reset(lexing::u8string_view_with_newlines(input), position(7, 3), 3);

    h.testing_expr();

    const auto tokens = h.collector.extract_hl_symbols();
    ASSERT_EQ(tokens.size(), 3uz);
    EXPECT_EQ(tokens[0].token_range, range({ 7, 3 }, { 7, 5 }));
    EXPECT_EQ(tokens[0].scope, hl_scopes::string);
    EXPECT_EQ(tokens[1].token_range, range({ 8, 5 }, { 8, 6 }));
    EXPECT_EQ(tokens[1].scope, hl_scopes::string);
    EXPECT_EQ(tokens[2].token_range, range({ 9, 255 }, { 9, 257 }));
    EXPECT_EQ(tokens[2].scope, hl_scopes::string);
}

TEST(variable_line_geometry, range_slicing_uses_each_lines_geometry)
{
    const std::array layout = {
        semantics::source_line_layout { 3, 8 },
        semantics::source_line_layout { 5, 7 },
        semantics::source_line_layout { 20, 22 },
    };
    semantics::range_provider provider;
    auto remaining = range({ 4, 6 }, { 6, 21 });

    EXPECT_EQ(provider.take_line_range(remaining, layout, 4), range({ 4, 6 }, { 4, 8 }));
    EXPECT_EQ(remaining.start, position(5, 5));
    EXPECT_EQ(provider.take_line_range(remaining, layout, 4), range({ 5, 5 }, { 5, 7 }));
    EXPECT_EQ(remaining.start, position(6, 20));
    EXPECT_EQ(remaining, range({ 6, 20 }, { 6, 21 }));
}

TEST(variable_line_geometry, model_highlighting_skips_substitution_fragments)
{
    using range_map_entry = semantics::range_provider::range_map_entry;
    const std::array mappings = {
        range_map_entry { { 0, false }, range({ 10, 5 }, { 10, 7 }) },
        range_map_entry { { 2, true }, range({ 10, 18 }, { 11, 22 }) },
        range_map_entry { { 4, false }, range({ 11, 30 }, { 11, 32 }) },
    };
    const std::array layout = {
        semantics::source_line_layout { 0, 20 },
        semantics::source_line_layout { 16, 40 },
    };
    const semantics::range_provider provider(mappings, layout, 10);

    auto remaining = range({ 0, 1 }, { 0, 5 });
    size_t line_index = 0;
    bool final_fragment_consumed = false;
    range fragment;
    std::vector<range> fragments;
    while (provider.take_highlight_fragment(remaining, layout, line_index, final_fragment_consumed, fragment))
        fragments.push_back(fragment);

    EXPECT_EQ(fragments, (std::vector<range> { range({ 10, 6 }, { 10, 7 }), range({ 11, 30 }, { 11, 31 }) }));
    EXPECT_EQ(remaining.start, remaining.end);
}
