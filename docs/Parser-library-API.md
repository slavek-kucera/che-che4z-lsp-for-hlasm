# Parser library API

The parser library exposes its workspace manager as its main public coordination API. The language server consumes this C++ interface and translates protocol messages to its operations.

The public interfaces cover document and workspace state, configuration and external-file integration, parsing and diagnostic notifications, language queries, output retrieval, and debugger configuration and control. The language server translates protocol messages into these operations and adapts library responses to LSP or DAP messages.

The API’s main groups are:

- **Document and workspace state:** open/change/close files, watched-file changes, and workspace folder changes.
- **Analysis results:** diagnostics and queries such as definition, references, hover, completion, semantic tokens, document symbols, folding ranges, branch information, and generated output.
- **Configuration and file providers:** configuration retrieval/invalidation, external source files, and virtual files.
- **Debugging:** debugger configuration, breakpoints, stepping, and retrieval of stack frames, scopes, variables, and evaluated expressions.

See `parser_library/include/workspace_manager.h` and the related public headers for the current signatures. This page summarizes the API areas rather than maintaining a duplicate method-by-method reference.
