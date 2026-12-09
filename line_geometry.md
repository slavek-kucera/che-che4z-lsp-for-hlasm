# Fixed line geometry survey

This survey groups fixed HLASM source geometry and related record-format assumptions by code area. Each finding has a short summary and direct source references.

**Column convention:** HLASM columns are described one-based when referring to source-format columns. `position.column` and many parser indices are zero-based. Thus the standard continuation indicator is physical column 72 / index 71, and continued text starts in physical column 16 / index 15.

## Parser and core source geometry

### 1. Default logical-line layout

**Summary:** The extractor accepts layout arguments, but standard, DBCS, and copy defaults all use `{ begin = 1, end = 71, continuation = 16 }`. Most production extraction paths pass these defaults. The argument comments allow begin 1–40, end 41–80, and continuation `begin + 1`–40 (or 0 to disable); end 80 also disables continuation handling.

**Affected code:**

- [`logical_line.h`](parser_library/src/lexing/logical_line.h#L252) and [`default_ictl` definitions](parser_library/src/lexing/logical_line.h#L258)
- Standard/copy extraction in [`opencode_provider.cpp`](parser_library/src/processing/opencode_provider.cpp#L592), [`opencode_provider.cpp`](parser_library/src/processing/opencode_provider.cpp#L891), and [`opencode_provider.cpp`](parser_library/src/processing/opencode_provider.cpp#L919)
- [`folding.cpp`](parser_library/src/lsp/folding.cpp#L88)

### 2. Continuation detection bypasses extractor geometry

**Summary:** `is_continued_line` independently checks character index 71. It has no layout argument, so its behavior stays at the standard column even when another extractor layout is used.

**Affected code:**

- [`tools.cpp`](parser_library/src/lexing/tools.cpp#L53)
- CICS and DB2 continuation skipping in [`cics_preprocessor.cpp`](parser_library/src/processing/preprocessors/cics_preprocessor.cpp#L1927) and [`db2_preprocessor.cpp`](parser_library/src/processing/preprocessors/db2_preprocessor.cpp#L1051)
- Macro preview continuation scans in [`item_convertors.cpp`](parser_library/src/lsp/item_convertors.cpp#L283) and [`item_convertors.cpp`](parser_library/src/lsp/item_convertors.cpp#L346)

### 3. Parser remapping resumes at column 15

**Summary:** The parser retains per-line `line_limits`, but the next-line offset is fixed at 15. Concatenation range reconstruction repeats the same assumption and marks it with a TODO. Opencode also resets parser source and logical columns to zero based on the default begin column.

**Affected code:**

- [`parser_impl.h`](parser_library/src/parsing/parser_impl.h#L68) and [`parser_impl.cpp`](parser_library/src/parsing/parser_impl.cpp#L184)
- [`concatenation.cpp`](parser_library/src/semantics/concatenation.cpp#L71)
- [`opencode_provider::feed_line`](parser_library/src/processing/opencode_provider.cpp#L227)

### 4. Highlight splitting and a continuation-position workaround

**Summary:** Highlighting defaults to continuation-text column 15 and indicator column 71. Multiline symbols are split using those values. Closest-instruction lookup has a separate special case for a query at column 15.

**Affected code:**

- Defaults in [`highlighting_info.h`](parser_library/src/semantics/highlighting_info.h#L34) and [`highlighting_info.h`](parser_library/src/semantics/highlighting_info.h#L35)
- Token splitting in [`source_info_processor.cpp`](parser_library/src/semantics/source_info_processor.cpp#L51)
- Query workaround in [`file_info.cpp`](parser_library/src/lsp/file_info.cpp#L99)

### 5. ICTL values are checked but not applied to active geometry

**Summary:** The checker defaults omitted operands to begin 1, end 72, and continuation 16; it validates begin 1–40, end 41–80, continuation 2–40, end at least begin + 5, and continuation after begin. I found no path that feeds these checked operands into the active extractor or highlighting settings; extraction still uses the defaults above.

**Affected code:**

- Default and checks in [`asm_instr_check.cpp`](parser_library/src/checking/asm_instr_check.cpp#L556), with bounds in [`asm_instr_check.h`](parser_library/src/checking/asm_instr_check.h#L46)
- Default extraction path in [`opencode_provider.cpp`](parser_library/src/processing/opencode_provider.cpp#L891)

### 6. AREAD, PUNCH, and AINSERT use 80-character records

**Summary:** AREAD highlights only the first 80 characters and pads returned records to 80. The shared checker limit is also used for AINSERT and PUNCH record validation.

**Affected code:**

- AREAD highlighting and record padding in [`opencode_provider.cpp`](parser_library/src/processing/opencode_provider.cpp#L90), [`opencode_provider.cpp`](parser_library/src/processing/opencode_provider.cpp#L109), [`opencode_provider.cpp`](parser_library/src/processing/opencode_provider.cpp#L154), and [`opencode_provider.cpp`](parser_library/src/processing/opencode_provider.cpp#L172)
- Limit definition in [`asm_instr_check.h`](parser_library/src/checking/asm_instr_check.h#L39), AINSERT use in [`asm_processor.cpp`](parser_library/src/processing/instruction_sets/asm_processor.cpp#L894), and PUNCH use in [`asm_processor.cpp`](parser_library/src/processing/instruction_sets/asm_processor.cpp#L1398)

## Preprocessors

### 7. Shared preprocessor range mapping and highlighting

**Summary:** Flattened preprocessor match ranges map across lines using a default line limit of 71 and continuation start of 15. Common highlighting also defaults to 15, and the logical-line overload emits the continuation token at 71 and ignored text from 72.

**Affected code:**

- Defaults in [`preprocessor_utils.h`](parser_library/src/processing/preprocessors/preprocessor_utils.h#L34) and [`preprocessor_utils.h`](parser_library/src/processing/preprocessors/preprocessor_utils.h#L69); range mapping in [`preprocessor_utils.cpp`](parser_library/src/processing/preprocessors/preprocessor_utils.cpp#L95)
- Preprocessor statement mapping in [`preprocessor_utils.cpp`](parser_library/src/processing/preprocessors/preprocessor_utils.cpp#L203)
- Common highlighting defaults in [`preprocessor.h`](parser_library/src/processing/preprocessor.h#L113) and continuation/ignored token positions in [`preprocessor.cpp`](parser_library/src/processing/preprocessor.cpp#L92)

### 8. CICS has a custom continuation start and fixed output wrapping

**Summary:** CICS extracts with `{ 1, 71, 2 }`, so continuation text starts at physical column 2. Its `*ASM` path truncates at the standard code boundary. Substituted output is split into a 72-character first chunk, then a 15-space prefix plus 56-character chunks.

**Affected code:**

- Custom extractor in [`cics_preprocessor.cpp`](parser_library/src/processing/preprocessors/cics_preprocessor.cpp#L1639)
- `*ASM` truncation and preview width in [`cics_preprocessor.cpp`](parser_library/src/processing/preprocessors/cics_preprocessor.cpp#L1559) and [`cics_preprocessor.cpp`](parser_library/src/processing/preprocessors/cics_preprocessor.cpp#L1641)
- Substitution wrapping in [`cics_preprocessor.cpp`](parser_library/src/processing/preprocessors/cics_preprocessor.cpp#L1811)

### 9. DB2 uses standard layout for SQL parsing and highlighting

**Summary:** DB2 line extraction and preview use the standard ICTL geometry. Its SQL-specific highlighting resumes operand spans at column 15; the source also explicitly notes that DB2 ignores ICTL.

**Affected code:**

- Logical-line extraction in [`db2_preprocessor.cpp`](parser_library/src/processing/preprocessors/db2_preprocessor.cpp#L105)
- SQL preview slice in [`db2_preprocessor.cpp`](parser_library/src/processing/preprocessors/db2_preprocessor.cpp#L584)
- ICTL note and highlighting override in [`db2_preprocessor.cpp`](parser_library/src/processing/preprocessors/db2_preprocessor.cpp#L1151) and [`db2_preprocessor.cpp`](parser_library/src/processing/preprocessors/db2_preprocessor.cpp#L1165)

### 10. Generated CICS and DB2 assembly uses literal fixed-format templates

**Summary:** Injected assembly records encode label and instruction placement through literal leading blanks and padding. This is output-template layout rather than input-range mapping.

**Affected code:**

- CICS `DFHEI*` records in [`cics_preprocessor.cpp`](parser_library/src/processing/preprocessors/cics_preprocessor.cpp#L1509) and [`cics_preprocessor.cpp`](parser_library/src/processing/preprocessors/cics_preprocessor.cpp#L1527)
- DB2 SQL mock code in [`db2_preprocessor.cpp`](parser_library/src/processing/preprocessors/db2_preprocessor.cpp#L955)

### 11. Endevor has no separate line-width rule

**Summary:** Endevor highlights its directive ranges through the shared preprocessor helpers; no Endevor-specific line-width constant was found.

**Affected code:**

- Directive highlighting call in [`endevor_preprocessor.cpp`](parser_library/src/processing/preprocessors/endevor_preprocessor.cpp#L167)
- Shared range adjustment in [`preprocessor_utils.cpp`](parser_library/src/processing/preprocessors/preprocessor_utils.cpp#L203)

## VS Code client

### 12. Continuation editing and language detection use fixed columns

**Summary:** The extension defines continuation column 71 and 15 initial blanks. Editing and comment detection use these values; language detection also rejects candidate lines longer than 80.

**Affected code:**

- Constants in [`constants.ts`](clients/vscode-hlasmplugin/src/constants.ts#L28) and [`constants.ts`](clients/vscode-hlasmplugin/src/constants.ts#L29)
- Continuation editing and comment detection in [`continuationHandler.ts`](clients/vscode-hlasmplugin/src/continuationHandler.ts#L74) and [`commentEditorCommands.ts`](clients/vscode-hlasmplugin/src/commentEditorCommands.ts#L39)
- Language detection in [`hlasmLanguageDetection.ts`](clients/vscode-hlasmplugin/src/hlasmLanguageDetection.ts#L81)

### 13. TextMate grammar hardcodes source and listing boundaries

**Summary:** The shared grammar template uses 71-character bounds for source tokens, detects the continuation marker after 71 characters and sequence data after 72, and assumes 15-column continuation indentation. The generator adds 40-column and 49-column listing offsets and Endevor prefixes. Changing source geometry without updating these rules would leave editor tokenization inconsistent.

**Affected code:**

- Source bounds, continuation marker, sequence region, and 15-column rules in [`hlasm_tmgrammar_template.txt`](clients/vscode-hlasmplugin/scripts/syntaxes/hlasm_tmgrammar_template.txt#L57), [`hlasm_tmgrammar_template.txt`](clients/vscode-hlasmplugin/scripts/syntaxes/hlasm_tmgrammar_template.txt#L127), [`hlasm_tmgrammar_template.txt`](clients/vscode-hlasmplugin/scripts/syntaxes/hlasm_tmgrammar_template.txt#L219), [`hlasm_tmgrammar_template.txt`](clients/vscode-hlasmplugin/scripts/syntaxes/hlasm_tmgrammar_template.txt#L619), and [`hlasm_tmgrammar_template.txt`](clients/vscode-hlasmplugin/scripts/syntaxes/hlasm_tmgrammar_template.txt#L627)
- Listing offsets and variants in [`tmgrammarGenerator.ts`](clients/vscode-hlasmplugin/scripts/syntaxes/tmgrammarGenerator.ts#L22), [`tmgrammarGenerator.ts`](clients/vscode-hlasmplugin/scripts/syntaxes/tmgrammarGenerator.ts#L24), and [`tmgrammarGenerator.ts`](clients/vscode-hlasmplugin/scripts/syntaxes/tmgrammarGenerator.ts#L25)
- Grammar generation and registration in [`package.json`](clients/vscode-hlasmplugin/package.json#L80) and [`package.json`](clients/vscode-hlasmplugin/package.json#L238)

### 14. Listing support has its own fixed-column layouts

**Summary:** Listing parsing assumes 15-space address rows, 111-character page-header prefixes, and distinct short/long code positions. Short source ranges begin at column 40; long ranges begin at 49; the source range spans 72 columns. Symbol isolation uses right bounds 111 and 120 and continues at the 15-column indent.

**Affected code:**

- Listing regexes and page-header width in [`hlasmListingServices.ts`](clients/vscode-hlasmplugin/src/hlasmListingServices.ts#L47) and 15-space address patterns in [`hlasmListingServices.ts`](clients/vscode-hlasmplugin/src/hlasmListingServices.ts#L62)
- Source range in [`hlasmListingServices.ts`](clients/vscode-hlasmplugin/src/hlasmListingServices.ts#L173) and code bounds in [`hlasmListingServices.ts`](clients/vscode-hlasmplugin/src/hlasmListingServices.ts#L546)

### 15. Download and external-file paths assume fixed records

**Summary:** Job-card splitting uses 72 characters; fixed-block dataset transfers require 80-byte records.

**Affected code:**

- [`hlasmDownloadCommands.ts`](clients/vscode-hlasmplugin/src/hlasmDownloadCommands.ts#L218), [`hlasmDownloadCommands.ts`](clients/vscode-hlasmplugin/src/hlasmDownloadCommands.ts#L403), and [`hlasmDownloadCommands.ts`](clients/vscode-hlasmplugin/src/hlasmDownloadCommands.ts#L416)
- [`hlasmExternalFilesMF.ts`](clients/vscode-hlasmplugin/src/hlasmExternalFilesMF.ts#L212)

## Language-server and workspace presentation

### 16. LSP ranges and previews retain fixed width limits

**Summary:** Workspace inactive-statement and unused-macro ranges now end at the actual source line length in UTF-16 columns. Branch navigation clamps at 80, semantic-token encoding caps cross-column lengths at 72, and macro previews truncate source lines at 72.

**Affected code:**

- Workspace fade ranges in [`workspace.cpp`](parser_library/src/workspaces/workspace.cpp#L438) and [`workspace.cpp`](parser_library/src/workspaces/workspace.cpp#L519)
- Branch position cap in [`lsp_analyzer.cpp`](parser_library/src/processing/statement_analyzers/lsp_analyzer.cpp#L671)
- Semantic-token length cap in [`feature_language_features.cpp`](language_server/src/lsp/feature_language_features.cpp#L446)
- Macro preview truncation in [`item_convertors.cpp`](parser_library/src/lsp/item_convertors.cpp#L225)

## Overall finding

Per-line lengths are preserved in parts of the parser, and extractor arguments can represent other layouts. However, parser continuation mapping, preprocessor range adjustment, highlighting, TextMate tokenization, listing parsing, and editor continuation support each reconstruct geometry from fixed values. I found no propagation from validated ICTL operands into the active extractor or highlighting settings. The `range_provider` implementation itself did not show a separate hardcoded line-width assumption in this survey.

Numeric matches unrelated to source/listing geometry, such as register values, response codes, and hexadecimal bases, are excluded.
