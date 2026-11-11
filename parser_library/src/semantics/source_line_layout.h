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

#ifndef HLASMPLUGIN_PARSERLIBRARY_SOURCE_LINE_LAYOUT_H
#define HLASMPLUGIN_PARSERLIBRARY_SOURCE_LINE_LAYOUT_H

#include <cstddef>

namespace hlasm_plugin::parser_library::semantics {

// UTF-16 source columns occupied by one logical-line segment.
struct source_line_layout
{
    size_t start_column;
    size_t end_column;
};

} // namespace hlasm_plugin::parser_library::semantics

#endif
