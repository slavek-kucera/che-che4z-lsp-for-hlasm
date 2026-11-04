# Semantic information and diagnostics

The analyzer collects semantic information while processing source so workspace queries can answer editor requests without rerunning the full analysis for every query. Semantic structures are gathered by `semantics::collector`; source highlighting/token information is handled by `semantics::source_info_processor`. HLASM context tables retain symbol and processing information needed by language queries.

Diagnostics are emitted through diagnostic consumers and accumulated in `diagnosable_ctx`. The workspace manager retrieves and publishes updated diagnostics after analysis or configuration changes.

The server exposes definition, references, hover, completion, completion resolution, semantic tokens, document symbols, folding ranges, opcode suggestions, branch information, and generated output retrieval. See `language_server/src/lsp/feature_language_features.cpp` for the current request registrations and `parser_library/include/workspace_manager.h` for the library API.
