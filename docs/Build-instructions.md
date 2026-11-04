# Build instructions

This project builds a native HLASM language server and, optionally, VS Code extension packages. Use the repository presets and CI workflow as the reference for supported configurations.

## Requirements

- CMake 3.28 or newer
- A C++23 compiler supported by CMake
- Git, for external sources
- Node.js and npm when building the VS Code client or VSIX
- Platform-specific toolchains and dependencies for the target (including Emscripten for WebAssembly)

## Configure and build

The `dev.debug` and `dev.release` configure presets use Ninja and place their output in `build/debug` and `build/release`. For example:

```sh
cmake --preset dev.debug
cmake --build build/debug
```

To build the native server and libraries without the VS Code package, configure with `-DBUILD_VSIX=OFF`. The `ci-*` presets in `CMakePresets.json` define the CI configurations and target toolchains. Use the matching build preset to build a CI configuration, for example:

```sh
cmake --preset ci-linux_x64
cmake --build --preset ci-linux_x64
```

The server executable is written to the configured runtime output directory. CI presets use `build/bin`. VSIX packaging is a separate client step and is disabled in the native CI preset by setting `BUILD_VSIX=OFF`.

To install a packaged extension, use VS Code’s **Install from VSIX...** command or run `code --install-extension <path-to-vsix>`. The desktop and web VSIX packages are distinct; install the package matching the target environment.

## CI build targets

The CI presets cover Windows x64 and ARM64, Linux x64, ARM64, and s390x, macOS x64 and ARM64, and WebAssembly. These are the configurations used by this project; they do not imply support for every host and toolchain combination. See `.github/workflows/CI.yml` and `CMakePresets.json` for compiler, SDK, and runner details.

The WebAssembly target requires the Emscripten SDK and Node.js. Its server runs in the browser/Node environment and does not provide TCP/IP transport.

## VS Code extension packages

The extension source is in `clients/vscode-hlasmplugin`. Install its npm dependencies with `npm ci`, then run `npm run compile` for the desktop extension or `npm run compile:web` for the web extension. Run `vsce` from that client directory to package the extension. CI produces separate desktop and web VSIX packages and stages the server binaries under the client’s `bin` directory.

## Tests

CTest is enabled by default. CI presets disable test discovery during configuration; see `.github/workflows/CI.yml` for how CI builds and runs native and extension tests. Test targets and commands can vary by platform and preset.
