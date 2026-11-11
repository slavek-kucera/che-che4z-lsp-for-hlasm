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

#ifndef SEMANTICS_RANGE_PROVIDER_H
#define SEMANTICS_RANGE_PROVIDER_H

#include <algorithm>
#include <cassert>
#include <iterator>
#include <span>
#include <utility>

#include "range.h"
#include "source_line_layout.h"

namespace hlasm_plugin::parser_library::semantics {

// state of range adjusting
enum class adjusting_state
{
    NONE,
    SUBSTITUTION,
    MODEL_REPARSE,
};

// class for computing range
class range_provider
{
public:
    using range_map_entry = std::pair<std::pair<size_t, bool>, range>;

private:
    range original_range;
    std::span<const range_map_entry> model_substitutions;
    std::span<const source_line_layout> model_line_layout;
    size_t model_line_layout_base = 0;
    adjusting_state state;

    [[nodiscard]] position adjust_model_position(position pos, bool end) const noexcept;

    template<typename Visitor>
    static void visit_source_fragments(range source,
        std::span<const source_line_layout> line_layout,
        size_t line_layout_base,
        Visitor&& visitor) noexcept
    {
        if (source.start.line >= source.end.line)
        {
            visitor(source);
            return;
        }

        if (line_layout.empty() || source.start.line < line_layout_base
            || source.end.line - line_layout_base >= line_layout.size())
        {
            assert(false && "Multiline highlight ranges require source line geometry");
            return;
        }

        auto start = source.start;
        for (auto line = source.start.line; line < source.end.line; ++line)
        {
            const auto row = line - line_layout_base;
            const position end(line, line_layout[row].end_column);
            if (start != end)
                visitor(range(start, end));

            const auto next_row = row + 1;
            start = position(line + 1, line_layout[next_row].start_column);
        }

        if (start != source.end)
            visitor(range(start, source.end));
    }

    template<typename Visitor>
    [[nodiscard]] range adjust_range_and_visit_model_highlight_fragments(range parsed, Visitor&& visitor) const noexcept
    {
        assert(state == adjusting_state::MODEL_REPARSE);
        assert(parsed.start.line == 0 && parsed.end.line == 0);
        assert(parsed.start.column <= parsed.end.column);

        const auto adjusted = adjust_range(parsed);
        const auto begin = parsed.start.column;
        const auto end = parsed.end.column;
        if (begin == end)
        {
            visitor(adjusted);
            return adjusted;
        }

        auto current = std::upper_bound(model_substitutions.begin(),
            model_substitutions.end(),
            begin,
            [](size_t column, const range_map_entry& entry) { return column < entry.first.first; });
        if (current != model_substitutions.begin())
            --current;

        const auto emit_fragment = [&](const range_map_entry& entry, size_t fragment_begin, size_t fragment_end) {
            const auto& [mapping, source] = entry;
            const auto [mapping_begin, is_variable] = mapping;
            if (is_variable)
            {
                visit_source_fragments(source, model_line_layout, model_line_layout_base, visitor);
                return;
            }

            const auto source_width = source.end.column - source.start.column;
            const auto fragment_begin_offset = fragment_begin - mapping_begin;
            const auto fragment_end_offset = fragment_end - mapping_begin;
            const auto source_begin_offset = std::min(fragment_begin_offset, source_width);
            const auto source_end_offset = std::min(fragment_end_offset, source_width);
            if (source_begin_offset >= source_end_offset)
                return;

            const auto mapped_begin = position(source.start.line, source.start.column + source_begin_offset);
            const auto mapped_end = position(source.start.line, source.start.column + source_end_offset);
            visit_source_fragments(range(mapped_begin, mapped_end), model_line_layout, model_line_layout_base, visitor);
        };

        const auto next = std::next(current);
        const auto current_begin = current->first.first;
        const auto current_end = next != model_substitutions.end() ? next->first.first : end;
        if (current_begin <= begin && end <= current_end)
        {
            emit_fragment(*current, begin, end);
            return adjusted;
        }

        for (; current != model_substitutions.end(); ++current)
        {
            const auto& [mapping, source] = *current;
            const auto mapping_begin = mapping.first;
            if (mapping_begin >= end)
                break;

            const auto following = std::next(current);
            const auto mapping_end = following != model_substitutions.end() ? following->first.first : end;
            const auto fragment_begin = std::max(begin, mapping_begin);
            const auto fragment_end = std::min(end, mapping_end);
            if (fragment_begin >= fragment_end)
                continue;

            emit_fragment(*current, fragment_begin, fragment_end);
        }

        return adjusted;
    }

public:
    explicit range_provider(range original_field_range, adjusting_state state);
    explicit range_provider(std::span<const range_map_entry> model_substitutions,
        std::span<const source_line_layout> model_line_layout,
        size_t model_line_layout_base);
    explicit range_provider();

    [[nodiscard]] range adjust_range(range r) const noexcept;
    template<typename Visitor>
    [[nodiscard]] range adjust_range_and_visit_highlight_fragments(range parsed,
        std::span<const source_line_layout> line_layout,
        size_t line_layout_base,
        Visitor&& visitor) const noexcept
    {
        switch (state)
        {
            case adjusting_state::NONE:
                visit_source_fragments(parsed, line_layout, line_layout_base, visitor);
                return parsed;

            case adjusting_state::SUBSTITUTION:
                visitor(original_range);
                return original_range;

            case adjusting_state::MODEL_REPARSE:
                return adjust_range_and_visit_model_highlight_fragments(parsed, std::forward<Visitor>(visitor));
        }

        assert(false && "Invalid range adjustment state");
        return parsed;
    }
    [[nodiscard]] const range& get_original_range() const noexcept { return original_range; }
};

} // namespace hlasm_plugin::parser_library::semantics
#endif
