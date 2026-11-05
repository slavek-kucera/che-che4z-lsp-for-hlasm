# Statement providers

Statement providers produce statements from open code, COPY members, and macro definitions. The processing manager checks them in priority order:

1. Macro definition provider
2. COPY definition provider
3. Open-code provider

After each statement, a higher-priority provider may become active, for example when a macro or COPY member is invoked.

The table shows how provider exhaustion affects each processor:

| Processor | Macro provider ends | COPY provider ends | Open-code provider ends |
| --- | --- | --- | --- |
| Open code | Continue | Continue | Finish |
| COPY definition | Finish | Continue | Finish |
| Macro definition | Finish | Continue | Finish |
| Lookahead | Finish | Continue | Finish |

When the open-code provider ends, its terminal condition finishes the remaining processors and analysis ends.

## Passing statements

HLASM operand formats depend on the instruction, which may not be known when a statement is first read. Providers can therefore store operand text as a string and request its format from the active processor. The handoff works as follows:

1. The provider reads the instruction field.
2. It calls the processor's `get_processing_status` method with that field.
3. The returned status identifies the operand format to parse.
4. The provider parses the statement in that format and passes it to the processor.

<img src="img/process_next.svg" alt="Current statement-provider and processor handoff sequence." />

## COPY and macro definition providers

`copy_statement_provider` and `macro_statement_provider` provide statements from an invoked COPY member or macro. When that stream ends, the manager selects the next available provider by priority.

During macro expansion, `ordinary_processor::NEST_LIMIT` limits the scope stack to 100 entries. The analyzer reports an error if the limit is exceeded. It also detects a COPY member already active in the current COPY nest and reports recursive COPY processing.

## Open-code provider

`opencode_provider` reads logical statements and parsed fields from the source through the [[Parser]].

## Statement-fields parser

The `statement_fields_parser` interface is passed to providers by the processing manager and is implemented by the parser. Providers use it to parse string-stored operands in a requested format. The open-code processor also uses it to reparse model statements after variable substitution.
