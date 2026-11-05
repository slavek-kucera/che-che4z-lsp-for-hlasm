# Macro tracer

The macro tracer lets a user follow HLASM analysis step by step, including conditional assembly, macro expansion, and COPY processing. The VS Code client uses DAP to control a trace and inspect its current state; the language server implements the DAP session and connects it to the parser library debugger.

## Debugger flow

`parser_library::debugging::debugger` launches analysis for an open-code source and implements `parser_library::processing::statement_analyzer`. Analysis runs as an awaitable task. The language server advances it through `analysis_step`, allowing the debugger to pause at entry, breakpoints, and statement or stack transitions, then resume when the client issues a control request.

<img src="img/macro_tracer_arch.svg" alt="Macro tracing through a DAP session, debugger, analyzer, statement callbacks, and HLASM context." />

The debugger supports source and function breakpoints, continue, pause, next, step in, step out, and disconnect. It reports stopped and exited events, along with assembler `MNOTE` and `PUNCH` output. Its public interface is declared in `parser_library/include/debugger.h`.

## State inspection

While analysis is stopped, DAP requests can retrieve stack frames, scopes, variables, and evaluated expressions. Frames reflect the active open-code, macro, and COPY processing context. Variable values come from the current HLASM context, including set symbols, macro parameters, and ordinary symbols.

The DAP requests are registered in `language_server/src/dap/dap_feature.cpp`. See [[IO handling]] for protocol transport and per-session execution.
