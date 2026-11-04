# LSP and DAP

The extension communicates with the language server using the Language Server Protocol (LSP) for editor language features and the Debug Adapter Protocol (DAP) for macro tracing. The language server translates protocol messages to parser-library workspace and debugger operations.

## Language Server Protocol

LSP uses JSON-RPC requests, responses, and notifications. The server supports document open/change/close synchronization, workspace-folder and watched-file updates, diagnostics, and language queries. Current queries include definition, references, hover, completion and completion resolution, semantic tokens, document symbols, folding ranges, HLASM opcode suggestions, branch information, and generated-output retrieval. The language server also handles initialization, shutdown, cancellation, and extension-specific configuration/control requests.

## Debug Adapter Protocol

DAP uses its own request, response, and event message model. The HLASM debugger traces analysis rather than executing a generated binary. The client can set source and function breakpoints, launch or disconnect a trace, continue or pause, step in/over/out, inspect threads, stack frames, scopes and variables, and evaluate expressions. The DAP feature registration in `language_server/src/dap/dap_feature.cpp` defines the current supported requests.

For server feature registration and message routing, see [[LSP and DAP server]] and [[IO handling]].
