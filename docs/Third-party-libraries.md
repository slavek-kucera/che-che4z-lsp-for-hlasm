# Third-party libraries

The build uses these principal third-party C++ libraries:

- **Standalone Asio** provides native networking and I/O, including TCP transport. CMake fetches it from the Asio repository through `cmake/external_boost.cmake`.
- **JSON for Modern C++ (`nlohmann/json`)** parses and serializes JSON-RPC messages used by the language server and its integrations.
- **GoogleTest** is used by C++ tests when testing is enabled and is not required for a production build.

Pinned dependency sources and build options are defined in `cmake/external_*.cmake` and the root `CMakeLists.txt`.
