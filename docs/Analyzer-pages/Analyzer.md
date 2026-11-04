# Analyzer

The analyzer is the parser library facade for processing a HLASM source unit. It combines source parsing, HLASM context, statement processing, dependency access, diagnostics, and semantic information. The workspace layer supplies file identity, configuration, and dependency resolution.

## Processing flow

The analyzer builds parser and processing components around the supplied source and analyzer options. Processing updates HLASM context, emits diagnostics through a diagnostic context, and collects semantic tokens and other analysis results. `analyze()` runs analysis synchronously; `co_analyze()` exposes the asynchronous task used by workspace parsing and dependency processing.

The parser library also uses analyzers for dependencies such as macros and COPY members. These analyses share or receive the relevant HLASM context and processing/library information through `analyzer_options`; the exact options depend on the caller and are defined in `parser_library/include/analyzer.h`.

## Results and related components

The public analyzer interface exposes its context, diagnostics, semantic tokens, and performance metrics. Workspace-level code combines those results with file/dependency state and makes language queries available to the server, including definitions, references, hover, completion, document symbols, folding, branch information, and generated output.

The analyzer composes logical-line handling with HLASM context tables and processing components. Configured preprocessors transform the input before generated source is passed through statement processing. The processing manager drives statement processing, and diagnostics are accumulated in `diagnosable_ctx`.

See [[Processing manager]], [[Parser]], [[Preprocessors]], [[HLASM context tables]], and [[LSP data collector]] for component-specific details.
