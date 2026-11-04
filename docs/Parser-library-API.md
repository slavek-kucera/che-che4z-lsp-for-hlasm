# Parser library API

The parser library exposes its workspace manager as the main public coordination API. It is a C++ interface consumed by the language server; it is not simply LSP and DAP rewritten in C++.

The API covers document and workspace state, configuration and external-file integration, parsing and diagnostic notifications, language queries, output retrieval, and debugger configuration/tracing. The language server translates protocol messages into these operations and adapts library responses to LSP or DAP messages.

The API’s main groups are:

- **Document and workspace state:** open/change/close files, watched-file changes, and workspace folder changes.
- **Analysis results:** diagnostics and queries such as definition, references, hover, completion, semantic tokens, document symbols, folding ranges, branch information, and generated output.
- **Configuration and file providers:** configuration retrieval/invalidation, external source files, and virtual files.
- **Debugging:** debugger configuration and processing tracer operations used by DAP sessions.

See `parser_library/include/workspace_manager.h` and the related public headers for the current signatures. This page summarizes the API areas rather than maintaining a duplicate method-by-method reference.
