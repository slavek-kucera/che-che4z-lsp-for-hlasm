# Architecture visualization

The diagram shows the current high-level flow. LSP and DAP use separate processing queues: the language server has one LSP worker, while each DAP session has its own worker.

<img src="img/all_arch.svg" alt="Current architecture of the HLASM language-support extension, server, and parser library." />

Refer to the focused architecture pages for implementation details.
