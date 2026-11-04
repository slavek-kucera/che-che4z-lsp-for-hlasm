# Third-party libraries

The build fetches and uses the following principal third-party C++ dependencies:

- **Standalone Asio** — provides native networking and I/O support, including TCP transport. It is fetched from the Asio repository by `cmake/external_boost.cmake`.
- **JSON for Modern C++ (`nlohmann/json`)** — parses and serializes JSON-RPC messages used by the language server and its integrations.
- **GoogleTest** — used for C++ tests when testing is enabled; it is not required for a production-only build.

The pinned dependency sources and build options are maintained in `cmake/external_*.cmake` and the root `CMakeLists.txt`.
