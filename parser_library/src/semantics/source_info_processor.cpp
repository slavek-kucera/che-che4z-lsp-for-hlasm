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

#include "source_info_processor.h"

#include <algorithm>
#include <cassert>
#include <utility>

using namespace hlasm_plugin::parser_library;
using namespace hlasm_plugin::parser_library::semantics;

source_info_processor::source_info_processor(bool collect_hl_info)
    : collect_hl_info_(collect_hl_info) {};

void source_info_processor::process_hl_symbols(std::span<const token_info> symbols)
{
    for (const auto& symbol : symbols)
        add_hl_symbol(symbol);
}

void source_info_processor::finish()
{
    std::ranges::sort(hl_info_.lines, {}, [](const auto& e) { return e.token_range.start; });
}

lines_info source_info_processor::take_semantic_tokens() { return std::move(hl_info_.lines); }

void source_info_processor::add_hl_symbol(const token_info& symbol)
{
    if (!collect_hl_info_)
        return;

    assert(symbol.token_range.start.line == symbol.token_range.end.line);

    if (symbol.scope == hl_scopes::continuation)
    {
        hl_info_.cont_info.continuation_positions.push_back(
            { symbol.token_range.start.line, symbol.token_range.start.column });
    }

    hl_info_.lines.push_back(symbol);
}
