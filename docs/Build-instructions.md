# Build instructions

This project builds a native HLASM language server and, optionally, the VS Code extension packages. The repository presets and CI workflow are the maintained reference for supported build configurations.

## Requirements

- CMake 3.28 or newer
- A C++23 compiler supported by CMake
- Git, for external sources
- Node.js and npm when building the VS Code client or VSIX
- Platform-specific toolchains and dependencies for the target (including Emscripten for WebAssembly)

## Configure and build

The `dev.debug` and `dev.release` configure presets use Ninja and place their output under `build/debug` and `build/release`, respectively. For example:

```sh
cmake --preset dev.debug
cmake --build build/debug
```

To build just the native server and libraries without the VS Code package, configure with `-DBUILD_VSIX=OFF`. The project’s `ci-*` presets in `CMakePresets.json` document the CI configurations and target toolchains. Use the matching build preset when building a CI configuration, for example:

```sh
cmake --preset ci-linux_x64
cmake --build --preset ci-linux_x64
```

The server executable is emitted in the configured runtime output directory. The CI presets use `build/bin`. VSIX packaging is a separate client packaging step and is not the default output of the CI native build preset (`BUILD_VSIX=OFF`).

To install a packaged extension, use VS Code’s **Install from VSIX...** command or run `code --install-extension <path-to-vsix>`. The desktop and web VSIX packages are distinct; install the package matching the target environment.

## CI build targets

The current CI presets cover Windows x64 and ARM64, Linux x64, ARM64, and s390x, macOS x64 and ARM64, and WebAssembly. These are project CI configurations, not a guarantee that arbitrary host/toolchain combinations are supported. Consult `.github/workflows/CI.yml` and `CMakePresets.json` for the current compiler, SDK, and runner details.

The WebAssembly target requires the Emscripten SDK and Node.js. Its server runs in the browser/Node environment and does not provide TCP/IP transport.

## VS Code extension packages

The extension source is in `clients/vscode-hlasmplugin`. Install its npm dependencies with `npm ci`, then use `npm run compile` for the Node extension or `npm run compile:web` for the web extension. Packaging is performed with `vsce` from that client directory; CI produces separate desktop and web VSIX packages. The server binaries must be staged under the client’s `bin` directory for a complete package, as done by CI.

## Tests

CTest is enabled by default. CI presets disable test discovery during configuration; see `.github/workflows/CI.yml` for how CI builds and runs native and extension tests. Test targets and commands can vary by platform and preset.
