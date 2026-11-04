# Macro tracer

The macro tracer lets a user follow HLASM analysis step by step, including conditional assembly, macro expansion, and COPY processing. The VS Code client uses DAP to control a trace and inspect its current state; the language server implements the DAP session and connects it to the parser library debugger.

## Debugger flow

`parser_library::debugging::debugger` launches analysis for an open-code source and acts as a processing statement analyzer. Analysis is held as an awaitable task. The language server advances it through `analysis_step`, allowing the debugger to pause at entry, breakpoints, statement or stack transitions, and resume after the client issues a control request.

The debugger accepts source breakpoints and function breakpoints and supports continue, pause, next, step in, step out, and disconnect. It reports stopped and exited events, along with assembler `MNOTE` and `PUNCH` output. The current public debugger interface is in `parser_library/include/debugger.h`.

## State inspection

While analysis is stopped, DAP requests can retrieve stack frames, scopes, variables, and evaluated expressions. Frames reflect the active open-code, macro, and COPY processing context. Variable values come from the current HLASM context, including set symbols, macro parameters, and ordinary symbols.

The DAP request set is registered in `language_server/src/dap/dap_feature.cpp`; protocol transport and per-session execution are described in [[IO handling]].
