# Language server overview

The language server adapts LSP and DAP messages to parser-library operations. Native streams use standard input/output or TCP; WebAssembly has a dedicated web transport. The I/O loop decodes messages and routes them to LSP handling, DAP sessions, or supporting services such as external-file and virtual-file providers.

The LSP server processes its own incoming queue on an LSP worker thread. Each DAP session has an independent queue and worker. Protocol servers dispatch messages to registered feature handlers, which validate arguments, call the workspace manager, and serialize results or notifications.

## Example: hover request

For a hover request, the LSP feature reads the document URI and cursor position, calls `workspace_manager::hover`, and returns the result through the LSP response provider. The workspace uses the latest analysis results for that document. See [[IO-handling]] for transport and scheduling details.
