/*
 * Copyright (c) 2025 Broadcom.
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

#include "../common_testing.h"
#include "context/hlasm_context.h"
#include "parsing/parser_impl.h"

auto prepare_edge_case(std::string_view text)
{
    struct result_t
    {
        hlasm_context ctx;
        parsing::parser_holder h = { ctx, nullptr };

        result_t(std::string_view t) { h.reset(lexing::u8string_view_with_newlines(t), {}, 10); }
    };
    return result_t(text);
}

TEST(parser_edge_cases, mac_ops_empty)
{
    auto [_, h] = prepare_edge_case("(");

    auto ops = h.macro_ops(true);

    EXPECT_TRUE(ops.empty());
}

TEST(parser_edge_cases, ca_args_empty)
{
    auto [_, h] = prepare_edge_case(" (");

    h.op_rem_body_ca_branch();

    EXPECT_TRUE(h.collector.current_operands().value.empty());
}

TEST(parser_edge_cases, ca_args_generic_ord)
{
    auto [_, h] = prepare_edge_case("(");

    auto res = h.op_rem_body_asm(processing::processing_form::ASM_GENERIC_ORD, true, false);

    ASSERT_TRUE(res);

    EXPECT_TRUE(res->operands.empty());
}

TEST(parser_edge_cases, ca_args_generic_pseudo_empty_ord)
{
    auto [_, h] = prepare_edge_case(",");

    auto res = h.op_rem_body_asm(processing::processing_form::ASM_GENERIC_ORD, true, false);

    ASSERT_TRUE(res);

    EXPECT_EQ(res->operands.size(), 2);
}

TEST(parser_edge_cases, ca_args_generic_pseudo_empty_text)
{
    auto [_, h] = prepare_edge_case(",");

    auto res = h.op_rem_body_asm(processing::processing_form::ASM_GENERIC_TEXT, true, false);

    ASSERT_TRUE(res);

    EXPECT_EQ(res->operands.size(), 2);
}

TEST(parser_edge_cases, ca_args_alias)
{
    auto [_, h] = prepare_edge_case(",");

    auto res = h.op_rem_body_asm(processing::processing_form::ASM_ALIAS, true, false);

    ASSERT_TRUE(res);

    EXPECT_TRUE(res->operands.empty());
}

TEST(parser_edge_cases, lookahead_invalid_arg_ord)
{
    auto [_, h] = prepare_edge_case(" (");

    h.lookahead_operands_and_remarks_asm_ord();

    EXPECT_TRUE(h.collector.current_operands().value.empty());
}

TEST(parser_edge_cases, highlighting_uses_continuation_column)
{
    hlasm_context ctx;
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

TEST(parser_edge_cases, model_macro_text_highlighting_uses_range_map_fragments)
{
    const semantics::range_provider::range_map_entry mappings[] = {
        { { 0, false }, range({ 10, 7 }, { 10, 8 }) },
        { { 1, false }, range({ 11, 20 }, { 11, 21 }) },
    };
    const semantics::source_line_layout line_layout[] = { { 0, 8 }, { 15, 21 } };

    hlasm_context ctx;
    parsing::parser_holder h(ctx, nullptr);
    const auto status = std::make_pair(
        processing::processing_format(processing::processing_kind::ORDINARY, processing::processing_form::MAC),
        processing::op_code());
    h.prepare_parser(lexing::u8string_view_with_newlines("AB"),
        ctx,
        nullptr,
        semantics::range_provider(mappings, line_layout, 10),
        range({ 0, 0 }, { 0, 2 }),
        0,
        status);

    h.macro_ops(true);

    const auto tokens = h.collector.extract_hl_symbols();
    ASSERT_EQ(tokens.size(), 2uz);
    EXPECT_EQ(tokens[0].token_range, range({ 10, 7 }, { 10, 8 }));
    EXPECT_EQ(tokens[0].scope, hl_scopes::operand);
    EXPECT_EQ(tokens[1].token_range, range({ 11, 20 }, { 11, 21 }));
    EXPECT_EQ(tokens[1].scope, hl_scopes::operand);
}
