# Workspace manager overview

The parser library's `workspace_manager` is the public coordination layer for editor documents and workspaces. It routes document synchronization, workspace changes, language queries, configuration changes, diagnostics, and debugger operations to the corresponding workspace state.

<img src="img/ws_mngr_arch.svg" alt="Workspace-manager queue, workspace state, per-file analysis, and dependency resolution." />

## Request scheduling

`workspace_manager_impl` in `parser_library/src/workspace_manager.cpp` serializes workspace operations through a FIFO work queue. Notifications such as `did_open_file`, `did_change_file`, `did_close_file`, `did_change_watched_files`, `add_workspace`, and `remove_workspace` append work items. Queries such as `definition`, `references`, `hover`, `completion`, `semantic_tokens`, `document_symbol`, `folding`, `branch_information`, and `retrieve_output` also enqueue work and return results through `workspace_manager_response`.

The server calls `idle_handler` to advance the queue. The manager applies state changes in order and resumes asynchronous tasks incrementally. Parsing follows each workspace's pending parse requests. Before answering a language query, the manager drains pending analysis so the query sees results for all earlier document changes. It applies queued changes before parsing and publishes diagnostics as analysis progresses, rather than forcing a full parse after each notification.

If a file-change item reaches the front of the queue while analysis is suspended, the manager discards the active parse task before applying the change, then schedules analysis from the updated file state. The manager checks whether a query's response handle is still valid before running it. If the request was cancelled, it returns the LSP request-cancelled error without invoking the workspace query.

Some work items wait for external configuration responses. If the front item has unresolved requests, `idle_handler` returns and resumes processing when a response arrives. Configuration updates and workspace add/remove operations use the same queue as document work. `make_opcode_suggestion` is an exception: it computes and returns suggestions immediately, outside the queue.

## Workspace state and parsing

A `workspace` tracks files, configuration, dependencies, and results for one LSP workspace. Its `parse_file` operation processes pending work and returns parse results. The workspace schedules documents for analysis when their contents or relevant watched files change, and reparses dependants when a dependency changes. Configuration changes can also invalidate results and schedule analysis.

The file manager supplies file contents. `file` objects represent both documents edited through LSP and files read from storage; dedicated providers support virtual and external files. Workspace files may come from remote or virtual sources, and the library does not necessarily hold current contents for every file under a workspace folder.

## Dependency resolution

The workspace implements `parse_lib_provider` for analysis. When a COPY statement or macro call needs another source, the provider resolves it through the configured processor group and library settings, retrieves it through the appropriate file provider, and analyzes it in the caller's `hlasm_context`. The workspace records discovered dependencies so that changes can invalidate dependent results.

Local libraries are read from storage. Non-local files and directory listings can be requested asynchronously from the client extension through the external-file interface. See [[External source integration]] for this provider boundary and [[Libraries configuration]] for the library configuration that selects those resources.

## Analysis results and diagnostics

The analyzer owns or references HLASM context according to the analysis options and produces diagnostics, semantic tokens, and processing metrics. Workspace results retain information needed by language feature queries, including definitions, references, hover, completion, document symbols, folding ranges, branch information, and generated outputs.

Diagnostics are accumulated in `diagnosable_ctx` during analysis. Workspace and workspace-manager APIs expose analysis and configuration diagnostics to the language server.

<img src="img/diagnostics_flow.svg" alt="Collection of analysis and configuration diagnostics and publication to the LSP client." />

## File and processor implementation

Per-file processing state is held by the private workspace component `processor_file_components`. The `file` interface abstracts file location, text, edit state, version, and freshness. See `parser_library/src/workspaces/workspace.h` and `parser_library/src/workspaces/file.h` for these internal boundaries.

## Debugging

The workspace manager also provides debugger configuration and tracing access used by DAP sessions. Debug requests are handled by the language server's DAP session layer; the parser library supplies workspace and analyzer state rather than owning the protocol message loop.
