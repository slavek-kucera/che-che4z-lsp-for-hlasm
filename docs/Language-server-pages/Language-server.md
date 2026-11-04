# Language server

The language server implements the Language Server Protocol (LSP) and the Debug Adapter Protocol (DAP), and exposes parser-library functionality to clients. It deserializes and serializes protocol messages, extracts method parameters, and serves requests by invoking the corresponding library operations.

The language server component is described in the following pages:
1. [[LSP and DAP]]
2. [[Language server overview]]
3. [[IO handling]]
4. [[LSP and DAP server]]
