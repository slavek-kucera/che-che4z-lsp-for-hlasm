# Parser

Parsing is implemented in hand-written C++ and combines source-line handling, lexical recognition, grammar, and operand parsing in one flow. Source text enters as UTF-8, with ranges tracked and converted as needed for LSP’s UTF-16 coordinates.

## Logical lines

`lexing::logical_line` represents one HLASM statement, potentially spanning multiple physical source lines. Each segment records code, continuation, ignored columns, line ending, and continuation errors. The extractor follows layout settings such as the ICTL begin, end, and continuation columns, and handles LF, CRLF, and CR line endings.

Logical-line extraction is part of the parser input flow. It preserves source ranges and supports reprocessing text and parsing operands that have been extracted or transformed. AINSERT text is integrated into that flow.

## Parsing flow

Parsing is driven in coordination with statement processing. The parser extracts statement fields and parses operands according to the active processing format, which can depend on the instruction or macro context. Some operands are parsed only after the processing manager determines their format; model and deferred operands have different handling from machine, assembler, and conditional-assembly operands.

The `parser_holder` in `parser_library/src/parsing/parser_impl.h` maintains source buffers, line and range state, parser context, and a semantic collector. Its methods parse label/instruction fields, operands, remarks, literals, and expressions. The processing manager and statement providers control when parsing or reparsing is needed.

The parser uses a range provider to keep source locations meaningful when parsing operand text that has been extracted or transformed. Parsed results are collected into semantic structures for statement fields, operands, and model-statement concatenations. Those structures feed instruction/statement processing, diagnostics, symbol context, and editor features. See `parser_library/src/lexing/logical_line.h`, `parser_library/src/parsing/parser_impl.h`, and related processing components for the implementation.
