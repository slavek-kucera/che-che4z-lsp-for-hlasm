# Instruction format validation

Instruction validation is split across the machine and assembler instruction paths. Conditional-assembly instructions are interpreted by the conditional-assembly processor, which checks their operands as part of execution.

## Machine instructions

Machine-instruction metadata is defined in `parser_library/src/instructions/instruction.h` and `parser_library/src/instructions/instruction.cpp`. It describes built-in instructions, operand formats and sizes, and mnemonic transformations. The machine processor uses this metadata to check machine and mnemonic operands through functions in `parser_library/src/checking/machine_check.cpp`.

Machine processing also updates ordinary-assembly state. It preprocesses the statement, registers literals, aligns the location counter, defines an instruction label when present, records unresolved operand checks for later symbol resolution, and reserves the instruction's storage.

## Assembler instructions

Assembler instructions use `checking::check_asm_ops` from `parser_library/src/checking/instruction_checker.cpp`. A map associates instruction names with instruction-specific classes derived from `assembler_instruction`; these classes validate labels, operand counts, operand forms, and instruction-specific constraints. Data-definition operands are validated by the handlers in `parser_library/src/checking/data_definition`.

The `ORG` operand diagram below illustrates one assembler instruction form:

<img src="img/org_diagram.svg" alt="Operand diagram for the ORG instruction." />

See `parser_library/src/checking/asm_instr_class.h` for the assembler instruction classes and `parser_library/src/checking/instruction_checker.cpp` for their registration.
