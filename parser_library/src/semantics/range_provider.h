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

public:
    explicit range_provider(range original_field_range, adjusting_state state);
    explicit range_provider(std::span<const range_map_entry> model_substitutions,
        std::span<const source_line_layout> model_line_layout,
        size_t model_line_layout_base);
    explicit range_provider();

    [[nodiscard]] range adjust_range(range r) const noexcept;
    // Returns the next visible source fragment and consumes its parsed interval.
    [[nodiscard]] bool take_highlight_fragment(range& parsed_remaining,
        std::span<const source_line_layout> parser_line_layout,
        size_t& parser_line_index,
        bool& final_fragment_consumed,
        range& source_fragment) const noexcept;
    // Returns the first source-line slice and advances the remaining mapped range.
    [[nodiscard]] range take_line_range(range& remaining,
        std::span<const source_line_layout> fallback_layout,
        size_t fallback_layout_base) const noexcept;
    // Returns the first source-line slice and advances the remaining mapped range.
    [[nodiscard]] static range take_line_range(
        range& remaining, size_t continuation_column, size_t continue_column) noexcept;
    [[nodiscard]] const range& get_original_range() const noexcept { return original_range; }
};

} // namespace hlasm_plugin::parser_library::semantics
#endif
