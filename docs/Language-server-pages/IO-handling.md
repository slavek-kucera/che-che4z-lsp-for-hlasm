# I/O handling

Native server streams provide framed JSON-RPC messages over standard input/output or TCP. WebAssembly has a separate web/worker stream implementation and does not provide TCP. The `server_streams` factory selects the appropriate implementation from the server options.

The main loop reads parsed JSON messages and passes them through `message_router`. Ordinary LSP traffic is queued for the LSP server worker. Routed messages are delivered to their registered service; DAP traffic is unwrapped and queued for the matching DAP session. External-file and virtual-file services are also connected through the router.

The LSP server owns its message queue and worker thread. Each DAP session owns a separate queue and worker thread, along with wrappers that map DAP session messages onto the routed transport. There is no shared `request_manager` queue that serializes LSP and DAP requests. Refer to `language_server/src/main.cpp`, `message_router`, and `dap/dap_session.cpp` for the current flow.
