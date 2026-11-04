# Semantic information and diagnostics

The analyzer collects semantic information during processing so workspace queries can answer editor requests without repeating the full analysis. `semantics::collector` gathers semantic structures, while `semantics::source_info_processor` handles source highlighting and token information. HLASM context tables retain symbol and processing data used by language queries.

Diagnostics are emitted through diagnostic consumers and accumulated in `diagnosable_ctx`. The workspace manager retrieves and publishes updated diagnostics after analysis or configuration changes.

The server supports definition, references, hover, completion and completion resolution, semantic tokens, document symbols, folding ranges, opcode suggestions, branch information, and generated-output requests. See `language_server/src/lsp/feature_language_features.cpp` for request registration and `parser_library/include/workspace_manager.h` for the library API.
