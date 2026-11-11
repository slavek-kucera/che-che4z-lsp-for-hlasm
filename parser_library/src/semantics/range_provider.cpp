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

position range_provider::adjust_model_position(position pos, bool end) const noexcept
{
    const auto first = std::next(model_substitutions.begin());
    const auto match = end
        ? std::lower_bound(first,
              model_substitutions.end(),
              pos.column,
              [](const range_map_entry& entry, size_t column) { return entry.first.first < column; })
        : std::upper_bound(
              first, model_substitutions.end(), pos.column, [](size_t column, const range_map_entry& entry) {
                  return column < entry.first.first;
              });
    const auto selected = match == first ? model_substitutions.begin() : std::prev(match);
    const auto& [d, r] = *selected;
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
    std::span<const range_map_entry> ms, std::span<const source_line_layout> line_layout, size_t line_layout_base)
    : model_substitutions(ms)
    , model_line_layout(line_layout)
    , model_line_layout_base(line_layout_base)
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
