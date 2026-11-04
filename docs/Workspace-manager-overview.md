# Workspace manager overview

The parser library workspace manager is the public coordination layer for editor documents and workspaces. It routes document synchronization, workspace changes, language queries, configuration changes, diagnostics, and debugger operations to the corresponding workspace state.

## Workspace state and parsing

A `workspace` tracks files, configuration, dependencies, and results for one LSP workspace. Its `parse_file` operation processes pending work and returns parse results. The workspace marks documents for parsing when their contents or relevant watched files change, and reparses dependants when a dependency changes. Configuration changes can also invalidate results and schedule reparsing.

File contents are provided through the file manager abstraction. File objects represent both documents edited through LSP and files read from storage; virtual files and externally supplied files are supported through dedicated providers. Avoid assuming that every workspace file is a local disk file or that the library always holds the current contents of every file under a workspace folder.

## Dependency resolution

The workspace implements the parse-library provider used during analysis. When COPY statements or macro calls require another source, the provider resolves it through the configured processor group and library configuration, obtains the file through the relevant file provider, and analyzes it in the caller’s HLASM context. Dependencies discovered during processing are recorded so changes can invalidate dependent results.

## Analysis results and diagnostics

The analyzer owns or references HLASM context according to the analysis options and produces diagnostics, semantic tokens, and processing metrics. Workspace results retain information needed by language feature queries, including definitions, references, hover, completion, document symbols, folding ranges, branch information, and generated outputs.

Diagnostics are accumulated in `diagnosable_ctx` during analysis. Workspace and workspace-manager APIs expose diagnostics to the language server; the implementation is not a tree of `diagnosable` objects collected by a root `collect_diags()` call. Configuration diagnostics are also managed as workspace configuration changes.

## File and processor implementation

The implementation details behind a workspace’s processor files are private workspace components (`processor_file_components`), not a public `processor_file` class derived from `file` and `processor`. The `file` interface abstracts file location, text, edit state, version, and freshness. See `parser_library/src/workspaces/workspace.h` and `file.h` for the current internal boundary.

## Debugging

The workspace manager also provides debugger configuration and tracing access used by DAP sessions. Debug requests are handled by the language server’s DAP session layer; the parser library supplies workspace and analyzer state rather than owning the protocol message loop.
