# HLASM context tables

`hlasm_context` stores semantic state used while processing HLASM: macros and COPY members, symbols, scopes, source positions, and ordinary-assembly state. An `analyzing_context` groups shared pointers to this HLASM context and a separate LSP context. Analyzer and dependency-processing components receive the context they need through their options.

The main HLASM context components are:

- Macro definitions and COPY member definitions.
- Interned identifiers and active HLASM opcodes.
- Global and system variables, plus a stack of local code scopes.
- A stack of active source contexts for open code, macro, and COPY processing.
- Ordinary-assembly symbols, sections, location counters, and symbol dependencies.
- Processing-frame data used to reconstruct source and expansion stacks.

The LSP context is separate from `hlasm_context`. It stores information collected for language-server queries and is shared through `analyzing_context` where needed.

## Macro definitions and invocations

A macro definition stores its identifier and parameter definitions, cached statements, sequence-symbol labels, source location, and COPY-nesting information associated with its statements. When called, it creates a macro invocation with parameter values for that call and a current-statement index. The invocation is held by a `code_scope` on the HLASM scope stack.

## Scopes and variables

Each `code_scope` represents open code or one active macro invocation. It contains local SET variables, the macro invocation when inside a macro, the scope's location-counter pointer, and the `ACTR` branch counter. Global variables and system variables are stored separately in `hlasm_context`.

Variable symbols include `SETA`, `SETB`, and `SETC` symbols, system variables, and macro parameters. Macro parameters belong to the active invocation; local and global SET variables use their corresponding scope or global storage. Sequence symbols are stored with macro definitions or, for open code, in the open-code sequence-symbol table.

<img src="img/variable_arch.svg" alt="Current variable-symbol class hierarchy." />

## COPY members and source state

The context stores COPY member definitions. A COPY invocation is pushed onto the active source context's COPY stack while the member is processed.

`hlasm_context` keeps active source entries in a source stack. Each `source_context` records the current instruction location, source indices, active COPY invocations, and processing kinds. Processing trace locations are represented separately by `processing_frame_tree`, whose parent-linked frames allow the analyzer and debugger to reconstruct the current open-code, macro, and COPY stack.

## Identifier storage

`id_storage` interns identifier strings and returns compact identifiers. Repeated values resolve to the same identifier, which lets context tables use identifiers as keys without storing duplicate strings.

## Ordinary assembly context

The ordinary-assembly context stores ordinary symbols, sections, location counters, literals, and symbol-dependency state. An ordinary symbol has a value and attributes. Its value can be absolute, relocatable, or unresolved; attributes include properties such as type, length, scale, and integer value.

<img src="img/ord_ctx_arch.svg" alt="Components of the ordinary-assembly context." />

A section contains one or more location counters. A location counter tracks storage and the unresolved spaces created when a length or address cannot yet be determined. `ORG` operations may retain multiple candidate location-counter states so the analyzer can resolve the next available location after dependencies become known.

An address represents section-relative bases, an offset, and any unresolved spaces it contains. Address arithmetic can combine or cancel bases and spaces, allowing a relocatable expression to resolve to an absolute value when its dependencies permit.

## Symbol dependencies

The dependency tables track unresolved ordinary symbols, symbol attributes, and location-counter spaces. A `resolvable` supplies its dependencies and can compute a value through the `dependency_solver`. When an input is unresolved, dependent statements are postponed; when symbols or spaces resolve, dependencies are updated and eligible statements are checked. The tables detect dependency cycles and report unresolved or cyclic definitions through diagnostics.

See `parser_library/src/context/hlasm_context.h`, `parser_library/include/analyzing_context.h`, `parser_library/src/context/source_context.h`, and `parser_library/src/context/ordinary_assembly` for the current structures.
