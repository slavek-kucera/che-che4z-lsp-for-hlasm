# Architecture overview

The project has three main parts: the VS Code client, the language server, and the parser library. The client starts and communicates with the server. The server handles LSP and DAP messages and delegates language analysis and workspace operations to the parser library.

The server supports standard input/output and TCP transports on native platforms. WebAssembly uses its web/worker transport and does not support TCP. The VS Code client also adds editor-specific behavior, including continuation editing, external source/configuration integration, and debugging support.

## Language server

The language server owns protocol handling, message routing, transport setup, and integration services such as external file/configuration requests and virtual files. Incoming LSP messages are routed to the LSP server thread. DAP messages are routed to an individual debugging session, which has its own worker and queue.

Protocol handlers are grouped into features. The LSP feature set includes text synchronization, workspace notifications, language features, and server lifecycle/control methods. DAP sessions handle debugger requests and events.

## Parser library

The parser library exposes a workspace manager API. It tracks workspace and file state, configuration, dependency relationships, parsing results, diagnostics, and debugger state. A workspace schedules analysis when source or configuration inputs change and resolves COPY and macro dependencies through configured libraries and external-file providers.

The analyzer processes source with its parser, HLASM context, and processing components. It offers synchronous `analyze()` and awaitable `co_analyze()` entry points. Results include diagnostics, semantic tokens, context information, and performance metrics; workspace-level queries expose language features and outputs such as symbols, folding ranges, branch information, and generated output.

## Client extension

The VS Code extension starts the appropriate server binary, configures the language client, and connects editor commands and providers to server capabilities. It also integrates macro tracing through DAP and provides client-side support for language detection, continuation handling, configuration diagnostics, external files/configuration, and output/listing views. See [[Extension]] for client behavior and [[Architecture visualization]] for the component flow.

## Parser library API

The parser library API is C++ rather than a one-to-one mirror of LSP/DAP. The workspace manager exposes operations and observers for document synchronization, workspace changes, language features, diagnostics, and debugging. Client/server protocol handlers translate messages to these API calls.
