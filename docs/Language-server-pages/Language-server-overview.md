# Language server overview

The language server adapts LSP and DAP messages to parser-library operations. Native streams use standard input/output or TCP; WebAssembly has a dedicated web transport. The I/O loop decodes messages and routes them to LSP handling, DAP sessions, or supporting services such as external-file and virtual-file providers.

<img src="img/lang_server.svg" alt="Routing of LSP and DAP messages and external-file or virtual-file requests in the language server." />

The LSP server processes its own incoming queue on an LSP worker thread. Each DAP session has an independent queue and worker. Protocol servers dispatch messages to registered feature handlers, which validate arguments, call the workspace manager or debugger, and serialize results or notifications.

## Example: hover request

For a hover request, the LSP feature reads the document URI and cursor position, calls `workspace_manager::hover`, and returns the result through the LSP response provider. The workspace uses the latest analysis results for that document. See [[IO-handling]] for transport and scheduling details.

<img src="img/hover_sequence.svg" alt="Sequence of a hover request through the LSP feature and workspace manager." />
