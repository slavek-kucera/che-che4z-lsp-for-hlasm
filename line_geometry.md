# Hardcoded line geometry survey

This survey groups production-code assumptions about HLASM source columns, continuation layout, and fixed-record widths by code area.

## Parser and core source geometry

The default logical-line extractor configuration is `{ begin = 1, end = 71, continuation = 16 }` in [`logical_line.h`](parser_library/src/lexing/logical_line.h#L258). In the resulting physical layout, source text occupies columns 1–71, the continuation indicator is in column 72, and text on a continued line starts in column 16. Parser `position.column` values are zero-based: these correspond to columns 0–70 for the source field, index 71 for the continuation indicator, and index 15 for continued text. The normal, DBCS, and copy variants share these defaults.

- [`logical_line.h`](parser_library/src/lexing/logical_line.h#L252) defines configurable extractor arguments, but the defaults are fixed at 1/71/16. Its documented bounds are begin 1–40, end 41–80, and continuation `begin + 1`–40 (or 0 to disable). Extraction uses these values to find code, the continuation indicator, and continuation-line text; an end value of 80 also disables continuation handling.
- Standard opencode and copy paths pass `default_ictl` or `default_ictl_copy` in [`opencode_provider.cpp`](parser_library/src/processing/opencode_provider.cpp#L891). LSP folding also uses the defaults ([`folding.cpp`](parser_library/src/lsp/folding.cpp#L88)).
- [`is_continued_line`](parser_library/src/lexing/tools.cpp#L53) independently checks character index 71 rather than accepting extractor geometry. CICS and DB2 use it while skipping continuation lines; macro-preview code uses it as well.
- [`parser_holder`](parser_library/src/parsing/parser_impl.h#L68) carries per-line `line_limits`, but its continuation offset `cont` is fixed at 15. Reset applies that offset while adjusting line limits in [`parser_impl.cpp`](parser_library/src/parsing/parser_impl.cpp#L184). The concatenation range mapper also resets each continued line to column 15, with a TODO, in [`concatenation.cpp`](parser_library/src/semantics/concatenation.cpp#L71).
- [`opencode_provider::feed_line`](parser_library/src/processing/opencode_provider.cpp#L227) resets the parser at source column 0 and logical column 0, with a comment tying that to `default_ictl.begin - 1`; changing the source begin column would require revisiting this offset too.
- [`continuation_info`](parser_library/src/semantics/highlighting_info.h#L28) defaults to continuation-text column 15 and continuation-indicator column 71. [`source_info_processor::add_hl_symbol`](parser_library/src/semantics/source_info_processor.cpp#L51) splits multiline tokens at the stored indicator column and starts following chunks at the passed continuation column, normally 15.
- [`file_info::find_closest_instruction`](parser_library/src/lsp/file_info.cpp#L98) has a separate continuation-specific workaround that treats a query at column 15 specially when checking the statement's last line.
- AREAD handling highlights the first 80 characters as a string and any remainder as ignored, and pads returned records to 80 characters ([`opencode_provider.cpp`](parser_library/src/processing/opencode_provider.cpp#L90)). The assembler checker also enforces 80-character string/record limits ([`asm_instr_check.h`](parser_library/src/checking/asm_instr_check.h#L39)).
- The ICTL checker defaults omitted operands to the conventional one-based values `begin = 1`, `end = 72`, and `continuation = 16`. It validates begin 1–40, end 41–80, continuation 2–40, requires end to be at least begin + 5, and requires continuation to follow begin ([`asm_instr_check.cpp`](parser_library/src/checking/asm_instr_check.cpp#L556), [`asm_instr_check.h`](parser_library/src/checking/asm_instr_check.h#L46)). I found no path that applies the checked operands to extractor or highlighting geometry; current extraction sites continue to pass the fixed defaults.

## Preprocessors

- Shared flattened-match ranges are remapped by [`range_adjuster`](parser_library/src/processing/preprocessors/preprocessor_utils.h#L27), whose default line limit is 71. Its default continuation column is 15 ([header](parser_library/src/processing/preprocessors/preprocessor_utils.h#L69)); the implementation advances by the line limit and resumes at the continuation column ([implementation](parser_library/src/processing/preprocessors/preprocessor_utils.cpp#L95)).
- The common preprocessor highlighting API defaults to continuation-text column 15 ([`preprocessor.h`](parser_library/src/processing/preprocessor.h#L113)). Its logical-line overload emits the continuation token at `default_ictl.end` (71) and ignored text from `default_ictl.end + 1` (72) in [`preprocessor.cpp`](parser_library/src/processing/preprocessor.cpp#L92).
- CICS has a custom extractor `{ 1, 71, 2 }` in [`cics_preprocessor.cpp`](parser_library/src/processing/preprocessors/cics_preprocessor.cpp#L1639), so its continuation text begins at column 2 (zero-based index 1). Its `*ASM` handling truncates at `default_ictl.end` ([line 1559](parser_library/src/processing/preprocessors/cics_preprocessor.cpp#L1559)); substituted output uses a 72-character first chunk, then a 15-space prefix and 56-character chunks ([line 1811](parser_library/src/processing/preprocessors/cics_preprocessor.cpp#L1811)).
- DB2 uses the standard layout. Its preview slices to the standard code area ([`db2_preprocessor.cpp`](parser_library/src/processing/preprocessors/db2_preprocessor.cpp#L584)); its custom SQL highlighting uses column 15 as the continuation-line start ([line 1165](parser_library/src/processing/preprocessors/db2_preprocessor.cpp#L1165)). DB2 also has a comment noting that it ignores ICTL ([line 1151](parser_library/src/processing/preprocessors/db2_preprocessor.cpp#L1151)).
- CICS and DB2 also inject generated assembly as literal fixed-format records. CICS `DFHEI*` records encode label/instruction columns through leading blanks and padding ([`cics_preprocessor.cpp`](parser_library/src/processing/preprocessors/cics_preprocessor.cpp#L1509)); DB2's SQL mock code does the same in its `replaced_line` templates ([`db2_preprocessor.cpp`](parser_library/src/processing/preprocessors/db2_preprocessor.cpp#L955)). This is output-template layout rather than input-range mapping.
- Endevor has no separate line-width constant in its directive matcher; its multiline range handling comes through the shared preprocessor range/highlighting helpers above.

## VS Code client

### Source editing and detection

The extension independently defines `continuationColumn = 71` and `initialBlanks = 15` in [`constants.ts`](clients/vscode-hlasmplugin/src/constants.ts#L28). Continuation editing, comment handling, and language detection use these values ([`continuationHandler.ts`](clients/vscode-hlasmplugin/src/continuationHandler.ts#L74), [`commentEditorCommands.ts`](clients/vscode-hlasmplugin/src/commentEditorCommands.ts#L39), [`hlasmLanguageDetection.ts`](clients/vscode-hlasmplugin/src/hlasmLanguageDetection.ts#L81)). Language detection also assumes a maximum source-line length of 80.

### TextMate grammar

The TextMate grammar is directly affected too. The shared [`hlasm_tmgrammar_template.txt`](clients/vscode-hlasmplugin/scripts/syntaxes/hlasm_tmgrammar_template.txt#L57) bounds source parsing with repeated 71-character limits; it detects the continuation marker after 71 characters and sequence data after 72 ([continuation and sequence rules](clients/vscode-hlasmplugin/scripts/syntaxes/hlasm_tmgrammar_template.txt#L619)). It also assumes a 15-column continuation indent and uses a 15-column check for illegal multiline content ([template](clients/vscode-hlasmplugin/scripts/syntaxes/hlasm_tmgrammar_template.txt#L127), [illegal-column rule](clients/vscode-hlasmplugin/scripts/syntaxes/hlasm_tmgrammar_template.txt#L219)). These rules affect ordinary source grammar as well as listing grammar, since the generator uses this template for both.

The generator adds listing-specific offsets: short listings skip 40 annotation columns and long listings skip 49; Endevor listing variants add a prefix ([`tmgrammarGenerator.ts`](clients/vscode-hlasmplugin/scripts/syntaxes/tmgrammarGenerator.ts#L22)). The generated grammars are produced by the `generate:tmgrammar` script and are the grammars registered by the extension ([`package.json`](clients/vscode-hlasmplugin/package.json#L80), [grammar contributions](clients/vscode-hlasmplugin/package.json#L238)). A source-geometry change would therefore need matching TextMate rule updates to keep editor tokenization aligned.

### Listing support

Listing parsing has its own fixed-column layout. The regex sets encode 15-space address rows and other fixed field widths; page-header matching expects 111 characters before the page number ([`hlasmListingServices.ts`](clients/vscode-hlasmplugin/src/hlasmListingServices.ts#L47)). Source ranges start at column 40 for short listings or 49 for long listings, plus an optional prefix, and span 72 columns ([`getCodeRange`](clients/vscode-hlasmplugin/src/hlasmListingServices.ts#L173)). Symbol isolation uses code-column bounds of 40–111 for short listings and 49–120 for long listings, again shifted by the optional prefix ([`codeColumns`](clients/vscode-hlasmplugin/src/hlasmListingServices.ts#L546)); it also checks continuation at the right bound and resumes on the next line at `initialBlanks` (15).

### Transfer record formats

The download path splits job-card records at 72 characters ([`hlasmDownloadCommands.ts`](clients/vscode-hlasmplugin/src/hlasmDownloadCommands.ts#L218)); fixed-block dataset paths require 80-byte records ([`hlasmExternalFilesMF.ts`](clients/vscode-hlasmplugin/src/hlasmExternalFilesMF.ts#L212)).

## Language-server and workspace presentation

- Workspace fade and unused-macro ranges end at column 80 ([`workspace.cpp`](parser_library/src/workspaces/workspace.cpp#L428)); branch navigation clamps its offset at 80 ([`lsp_analyzer.cpp`](parser_library/src/processing/statement_analyzers/lsp_analyzer.cpp#L671)).
- Semantic-token encoding has a 72-column cap ([`feature_language_features.cpp`](language_server/src/lsp/feature_language_features.cpp#L446)), and macro source previews truncate each line to 72 columns ([`item_convertors.cpp`](parser_library/src/lsp/item_convertors.cpp#L225)).

## Overall finding

Some parser inputs preserve per-line lengths, and extractor arguments can describe other layouts. However, continuation mapping, preprocessing range adjustment, highlighting, and extension editing still reconstruct geometry from fixed 71/15 values. The ICTL checker validates user-supplied geometry, but I found no propagation from those operands into the active extractor or highlighting settings. The `range_provider` implementation itself did not show a separate hardcoded line-width assumption in this survey.

Unrelated numeric matches—such as register numbers, response codes, hexadecimal bases, and table values—are excluded.
