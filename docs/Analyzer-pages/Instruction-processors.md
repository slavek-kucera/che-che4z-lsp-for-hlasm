# Instruction processors

The `ordinary_processor` dispatches open-code instructions to specialized processors. These components use [[expressions]] to evaluate operands and rely on [[Instruction format validation|instruction validators]] where applicable.

| Processor | Instruction family |
| --- | --- |
| `asm_processor` | Assembler instructions such as `CSECT`, `DSECT`, `LOCTR`, `EQU`, `DC`, `DS`, `COPY`, `EXTRN`, and `ORG` |
| `mach_processor` | Machine instructions and mnemonic codes |
| `macro_processor` | Macro calls |
| `ca_processor` | Conditional-assembly instructions such as `SET*`, `GBL*`, `ANOP`, `ACTR`, `AGO`, `AIF`, `MACRO`, and `MEND` |

`macro_processor` looks up and invokes macros in HLASM context. `asm_processor` updates ordinary-assembly state, including symbols, sections, and location counters. `mach_processor` checks instruction operands, resolves or postpones symbol-dependent checks, records instruction labels, and reserves instruction storage. `ca_processor` evaluates conditional-assembly instructions.
