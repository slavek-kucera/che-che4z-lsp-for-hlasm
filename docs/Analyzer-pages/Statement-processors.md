# Statement processors

HLASM statements can have different meanings in different contexts. For example, `COPY` is processed differently inside a macro than in open code, and lookahead may accept statements that ordinary processing would reject. The `processing_manager` switches among statement processors as analysis enters or leaves these contexts.

Processors use the `processing_state_listener` interface to ask the manager to change the active processor. It pushes a processor when processing enters a context and removes it when that work finishes.

## Statement structure

A `hlasm_statement` contains label, instruction, operand, and remark fields. `deferred_statement` stores the operand text as a string when its instruction format is not yet known. `resolved_statement` stores the parsed operands once the format is known.

For example, the instruction field in the macro body below is a parameter, so its operand format cannot be determined while the definition is collected:

```hlasm
         MACRO
         MAC      &INSTR
         &INSTR   3(2,0),13
         MEND
```

## COPY and macro definition processors

`copy_processor` and `macrodef_processor` collect statements and store COPY or macro definitions in the HLASM context. Definitions mainly contain deferred statements because variable symbols are unresolved and instruction aliasing can leave the instruction format unknown. The format is determined when the definition is later provided for processing.

Some statements, such as conditional-assembly instructions, have a known format while a definition is collected. In those cases, the provider reparses the statement using the required format.

## Lookahead processor

`lookahead_processor` searches subsequent statements when processing needs an unresolved ordinary-symbol attribute or sequence symbol. It stops when the requested information is found or the relevant providers are exhausted, then resumes from the saved source position.

## Open-code processor

`ordinary_processor` handles open-code statements. It resolves model statements after variable substitution, checks statements for validity, and dispatches instructions to the appropriate instruction processor.

Before processing each statement, the manager notifies registered `statement_analyzer` implementations. The default `lsp_analyzer` collects semantic information; the debugger implements the same interface to observe statements and control stepping. See [[Macro tracer]].

The manager starts `ordinary_processor` when processing open code. The table summarizes how the active processor responds to key instructions and an unresolved symbol:

| Processor | `END` | `COPY` | `MACRO` | `MEND` | Unresolved symbol |
| --- | --- | --- | --- | --- | --- |
| Open code | Finish | Start COPY | Start macro | Continue | Start lookahead |
| COPY definition | Continue | Continue | Continue | Continue | Continue |
| Macro definition | Continue | Start COPY | Continue | Finish | Continue |
| Lookahead | Finish | Start COPY | Continue | Continue | Continue |

A processor's `terminal_condition` determines whether an exhausted provider also ends that processor. For example, `copy_processor` does not finish itself; its terminal condition ends it when the relevant provider is exhausted.
