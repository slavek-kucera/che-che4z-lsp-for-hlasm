/*
 * Copyright (c) 2019 Broadcom.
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

#include "range_provider.h"

#include <algorithm>
#include <cassert>

#include "lexing/logical_line.h"

using namespace hlasm_plugin::parser_library;
namespace hlasm_plugin::parser_library::semantics {

range range_provider::adjust_range(range r) const noexcept
{
    using enum adjusting_state;
    switch (state)
    {
        default:
            assert(false);
            [[fallthrough]];

        case adjusting_state::NONE:
            return r;

        case adjusting_state::SUBSTITUTION:
            return original_range;

        case adjusting_state::MODEL_REPARSE:
            assert(r.start.line == 0 && r.end.line == 0);
            if (r.start != r.end)
                return range(adjust_model_position(r.start, false), adjust_model_position(r.end, true));

            auto adjusted = adjust_model_position(r.end, true);
            return range(adjusted, adjusted);
    }
}

bool range_provider::take_highlight_fragment(range& parsed_remaining,
    std::span<const source_line_layout> parser_line_layout,
    size_t& parser_line_index,
    bool& final_fragment_consumed,
    range& source_fragment) const noexcept
{
    switch (state)
    {
        case adjusting_state::NONE:
            if (parsed_remaining.start.line < parsed_remaining.end.line)
            {
                assert(parser_line_index + 1 < parser_line_layout.size());
                source_fragment = take_line_range(parsed_remaining,
                    parser_line_layout[parser_line_index].end_column,
                    parser_line_layout[parser_line_index + 1].start_column);
                ++parser_line_index;
                return true;
            }
            else if (!final_fragment_consumed)
            {
                source_fragment = parsed_remaining;
                parsed_remaining.start = parsed_remaining.end;
                final_fragment_consumed = true;
                return true;
            }
            return false;

        case adjusting_state::SUBSTITUTION:
            // The substituted text is not visible in the source. Its variable token
            // already has its own source scope.
            parsed_remaining.start = parsed_remaining.end;
            return false;

        case adjusting_state::MODEL_REPARSE: {
            if (parsed_remaining.start == parsed_remaining.end)
                return false;

            assert(parsed_remaining.start.line == 0 && parsed_remaining.end.line == 0);
            assert(parsed_remaining.start.column <= parsed_remaining.end.column);

            auto begin = parsed_remaining.start.column;
            const auto end = parsed_remaining.end.column;
            auto current = std::upper_bound(model_substitutions.begin(),
                model_substitutions.end(),
                begin,
                [](size_t column, const range_map_entry& entry) { return column < entry.first.first; });
            if (current != model_substitutions.begin())
                --current;

            for (; current != model_substitutions.end(); ++current)
            {
                const auto following = std::next(current);
                const auto segment_begin = std::max(begin, current->first.first);
                const auto segment_end =
                    std::min(end, following != model_substitutions.end() ? following->first.first : end);
                if (segment_begin >= segment_end)
                    continue;

                parsed_remaining.start = position(0, segment_end);
                begin = segment_end;

                if (current->first.second)
                    continue;

                const auto& mapped = current->second;
                assert(mapped.start.line == mapped.end.line);
                const auto source_width = mapped.end.column - mapped.start.column;
                const auto mapped_begin = std::min(segment_begin - current->first.first, source_width);
                const auto mapped_end = std::min(segment_end - current->first.first, source_width);
                if (mapped_begin >= mapped_end)
                    continue;

                source_fragment = range(position(mapped.start.line, mapped.start.column + mapped_begin),
                    position(mapped.end.line, mapped.start.column + mapped_end));
                return true;
            }

            parsed_remaining.start = parsed_remaining.end;
            return false;
        }
    }

    assert(false && "Invalid range adjustment state");
    parsed_remaining.start = parsed_remaining.end;
    return false;
}

range range_provider::take_line_range(
    range& remaining, std::span<const source_line_layout> fallback_layout, size_t fallback_layout_base) const noexcept
{
    auto line_layout = model_line_layout.empty() ? fallback_layout : model_line_layout;
    auto line_layout_base = model_line_layout.empty() ? fallback_layout_base : model_line_layout_base;
    if (remaining.start.line >= line_layout_base)
    {
        const auto row = remaining.start.line - line_layout_base;
        if (row + 1 < line_layout.size())
            return take_line_range(remaining, line_layout[row].end_column, line_layout[row + 1].start_column);
    }

    assert(state == adjusting_state::SUBSTITUTION && "Multiline ranges require source line geometry");
    return take_line_range(remaining, lexing::default_ictl.end, lexing::default_ictl.continuation - 1);
}

range range_provider::take_line_range(range& remaining, size_t continuation_column, size_t continue_column) noexcept
{
    assert(remaining.start.line < remaining.end.line);

    const auto result = range(remaining.start, position(remaining.start.line, continuation_column));
    remaining.start = position(remaining.start.line + 1, continue_column);
    return result;
}

position range_provider::adjust_model_position(position pos, bool end) const noexcept
{
    const auto& [d, r] = *std::prev(std::find_if(std::next(model_substitutions.begin()),
        model_substitutions.end(),
        [pos, end](const auto& s) { return pos.column < s.first.first + end; }));
    const auto& [column, var] = d;
    if (var)
        return end ? r.end : r.start;

    pos.column -= column;
    pos.column += r.start.column;
    pos.line += r.start.line;

    if (auto cmp = pos <=> r.end; cmp > 0 || (end == false && cmp >= 0))
        pos = r.end;

    return pos;
}

range_provider::range_provider(range original_range, adjusting_state state)
    : original_range(original_range)
    , state(state)
{}

range_provider::range_provider(
    std::span<const range_map_entry> ms, std::span<const source_line_layout> layout, size_t layout_base)
    : model_substitutions(ms)
    , model_line_layout(layout)
    , model_line_layout_base(layout_base)
    , state(adjusting_state::MODEL_REPARSE)
{
    assert(!model_substitutions.empty());
    assert(!model_line_layout.empty());
}

range_provider::range_provider()
    : original_range()
    , state(adjusting_state::NONE)
{}
} // namespace hlasm_plugin::parser_library::semantics
