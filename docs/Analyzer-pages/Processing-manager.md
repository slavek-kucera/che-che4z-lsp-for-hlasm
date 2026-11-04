# Processing manager

The processing manager coordinates statement sources and the processors that consume them. It owns the statement-provider and statement-processor stacks and advances them as analysis proceeds.

<img src="img/processing_manager_arch.svg" alt="Architecture of the processing manager" />

## Components

The analyzer supplies the manager with an open-code statement provider, an `analyzing_context`, the processing kind and dependency name, a parse-library provider, a statement-fields parser, and diagnostic and output handlers. The manager also registers statement analyzers. The default LSP analyzer collects semantic information; debugger analysis registers an analyzer that observes statements and controls stepping.

- **[[Statement providers]]** produce statements from open code, COPY members, and macro definitions. Providers are consulted in priority order: macro, COPY, then open code.
- **[[Statement processors]]** consume those statements. The manager can push and remove processors as processing enters or exits ordinary code, a macro or COPY definition, or lookahead.
- **[[Instruction processors]]** are contained by the ordinary processor and handle conditional-assembly, macro, assembler, and machine instructions.
- **[[Instruction format validation|Instruction format validators]]** check machine and assembler instruction operands. Conditional-assembly operands are checked during interpretation.

## Main loop

`processing_manager::co_step` selects the top statement processor and the next available provider. It gets a statement, updates processing metrics, and calls the registered statement analyzers before handing the statement to the processor. An analyzer, such as the debugger, can suspend processing. The coroutine yields between statements so asynchronous work can proceed.

When a processor finishes, or its terminal condition is met by an exhausted provider, the manager ends and removes that processor. Provider priority allows a nested macro or COPY stream to take precedence over open code. Attribute lookahead has a special provider-selection path that searches COPY and open-code streams.

## Initial state

The initial state depends on the processing kind:

- **ORDINARY**: adds the macro statement provider and starts the ordinary processor. The common COPY and open-code providers are also added.
- **COPY**: starts a COPY-definition processor, then adds the common COPY and open-code providers.
- **MACRO**: starts a macro-definition processor, then adds the common COPY and open-code providers.

Macro and COPY providers are available for nested dependencies during those processing modes. Additional processors, including lookahead, are pushed when statement processing requires them. The current definitions are in `parser_library/src/processing/processing_manager.cpp` and the statement processor/provider classes it constructs.
