# Language server overview

The language server adapts LSP and DAP messages to parser-library operations. Native streams use standard input/output or TCP; WebAssembly has a dedicated web transport. The I/O loop decodes messages and routes them to LSP handling, DAP sessions, or supporting services such as external-file and virtual-file providers.

The LSP server processes its own incoming queue on an LSP worker thread. Each DAP session has an independent queue and worker. Protocol servers dispatch messages to registered feature handlers, which validate arguments, call the workspace manager, and serialize results or notifications.

## Example: hover request

For a hover request, the LSP feature reads the document URI and cursor position from the request, calls the workspace-manager hover operation, then returns the result using the LSP response provider. The workspace uses the latest analysis results for that document. The exact transport and scheduling details are described in [[IO-handling]].
