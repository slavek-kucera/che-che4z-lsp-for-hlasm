# LSP and DAP servers

The common `server` class registers protocol methods and dispatches incoming JSON messages to handlers. `lsp::server` and `dap::server` provide protocol-specific lifecycle and response behavior. Their protocol handlers are organized into feature classes.

The LSP feature set currently includes document synchronization, workspace folder and watched-file notifications, language queries, semantic tokens, and server lifecycle/control methods. Language queries include definition, references, hover, completion and completion resolution, document symbols, folding ranges, plus HLASM-specific opcode suggestions, branch information, and output retrieval. The exact registered names are maintained in `language_server/src/lsp`.

The DAP feature handles debugger initialization, launch/configuration, breakpoints, stepping, stack and variable inspection, and debugger events. DAP sessions are created and managed independently; each session has its own worker and queue.

The language server maps protocol values to parser-library workspace-manager calls. The parser library does not implement the LSP or DAP wire protocols. See [[IO-handling]] for transport and routing, and [[Workspace-manager-overview]] for the parser-library boundary.
