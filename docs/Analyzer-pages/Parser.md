# Parser

Parsing is implemented in hand-written C++. Source-line handling, lexical recognition, grammar, and operand parsing work together in one flow. Source text enters as UTF-8, with ranges tracked and converted as needed for LSP's UTF-16 coordinates.

## Logical lines

`lexing::logical_line` represents one HLASM statement, which may span multiple physical lines. Each segment records code, continuation, ignored columns, line ending, and continuation errors. The extractor follows layout settings such as the `ICTL` begin, end, and continuation columns, and handles LF, CRLF, and CR line endings.

Logical-line extraction preserves source ranges and supports reprocessing extracted or transformed text and operands. `AINSERT` text uses the same flow.

## Parsing flow

Parsing is coordinated with statement processing. The parser extracts statement fields and parses operands according to the active processing format, which can depend on the instruction or macro context. Some operands are parsed only after the processing manager determines their format. Model and deferred operands are handled differently from machine, assembler, and conditional-assembly operands.

`parser_holder`, declared in `parser_library/src/parsing/parser_impl.h`, maintains source buffers, line and range state, parser context, and a semantic collector. Its methods parse label and instruction fields, operands, remarks, literals, and expressions. The processing manager and statement providers determine when parsing or reparsing is needed.

The parser uses a range provider to preserve source locations when parsing extracted or transformed operand text. It collects parsed statement fields, operands, and model-statement concatenations into semantic structures used by instruction processing, diagnostics, symbol context, and editor features. See `parser_library/src/lexing/logical_line.h`, `parser_library/src/parsing/parser_impl.h`, and the related processing components for implementation details.

## Operand representations

Parsed operands use different semantic structures for each processing format. Machine and assembler operands derive directly from `operand`; assembler operands share dependency checking and value conversion through `assembler_operand`. Other structures represent model, data-definition, conditional-assembly, macro, and empty operands. See `parser_library/src/semantics/operand_impls.h`.

<img src="img/operand_arch.svg" alt="Current semantic operand type hierarchy." />
