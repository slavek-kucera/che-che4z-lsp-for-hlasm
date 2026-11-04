# Language server

The purpose of the language server is to implement the Language Server Protocol (LSP) and the Debug Adapter Protocol (DAP) and provide access to the parser library. It deserializes and serializes protocol messages, extracts method parameters, and serves requests by invoking parser-library functionality.

The language server component is described in the following pages:
1. [[LSP and DAP]]
2. [[Language server overview]]
3. [[IO handling]]
4. [[LSP and DAP server]]
