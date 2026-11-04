# Architecture visualization

The diagram shows the current high-level flow. LSP and DAP use separate processing queues: the language server has one LSP worker, while each DAP debugging session has its own worker.

```mermaid
flowchart LR
    Client[VS Code extension / LSP client]
    Transport[Native stdio or TCP<br/>WebAssembly web transport]
    Main[Language server I/O and router]
    LSP[LSP server worker and queue]
    DAP[DAP session worker and queue]
    Services[External files, configuration<br/>and virtual files]
    Manager[Parser library workspace manager]
    Workspace[Workspace state, configuration<br/>and dependency resolution]
    Analyzer[Analyzer and HLASM processing]

    Client <--> Transport <--> Main
    Main --> LSP
    Main --> DAP
    Main <--> Services
    LSP <--> Manager
    DAP <--> Manager
    Manager --> Workspace --> Analyzer
    Analyzer --> Workspace
```

Refer to the focused architecture pages for implementation details.
