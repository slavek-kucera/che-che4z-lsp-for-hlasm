# I/O handling

Native server streams provide framed JSON-RPC messages over standard input/output or TCP. WebAssembly has a separate web/worker stream implementation and does not provide TCP. The `server_streams` factory selects the appropriate implementation from the server options.

The main loop reads JSON messages and passes them through `message_router`. It queues ordinary LSP traffic for the LSP server worker. The router delivers other messages to their registered services; it unwraps DAP traffic and queues it for the matching DAP session. External-file and virtual-file services also use the router.

The LSP server owns its message queue and worker thread. Each DAP session has a separate queue and worker thread, with wrappers that map session messages to the routed transport. See `language_server/src/main.cpp`, `message_router`, and `language_server/src/dap/dap_session.cpp` for the implementation.
