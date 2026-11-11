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

#ifndef HIGHLIGHTING_INFO
#define HIGHLIGHTING_INFO

#include <vector>

#include "protocol.h"

namespace hlasm_plugin::parser_library::semantics {

// vector of tokens
using lines_info = std::vector<token_info>;

// positions of continuation tokens
struct continuation_info
{
    std::vector<position> continuation_positions;
};

// representation of the information related to the server-side highlighting
struct highlighting_info
{
    // tokens in each line
    lines_info lines;
    // continuation information is needed for highlighting as well
    continuation_info cont_info;
};

} // namespace hlasm_plugin::parser_library::semantics

#endif
