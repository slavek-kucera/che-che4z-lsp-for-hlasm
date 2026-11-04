# Parser library API

The parser library's main public coordination interface is `workspace_manager`. The language server translates protocol messages into calls to this C++ API.

The public interfaces cover document and workspace state, configuration and external-file integration, parsing and diagnostic notifications, language queries, output retrieval, and debugger configuration and control. The language server maps LSP and DAP messages to these operations and adapts the responses to protocol messages.

The API is organized into these areas:

- **Document and workspace state:** open/change/close files, watched-file changes, and workspace folder changes.
- **Analysis results:** diagnostics and queries such as definition, references, hover, completion, semantic tokens, document symbols, folding ranges, branch information, and generated output.
- **Configuration and file providers:** configuration retrieval/invalidation, external source files, and virtual files.
- **Debugging:** debugger configuration, breakpoints, stepping, and retrieval of stack frames, scopes, variables, and evaluated expressions.

See `parser_library/include/workspace_manager.h` and the related public headers for current signatures. This page summarizes the API areas; the headers provide the method-level reference.
