# Extension

The project provides its editor interface as a Visual Studio Code extension. The extension starts the language server, configures the language client, and connects editor providers and commands to server capabilities. It also supports Theia, which can run VS Code extensions.

## Standard LSP extension

Upon activation, the extension starts the *Language Client* and *[[Language server]]*. Native builds use standard input/output by default. The extension can also start the native server over TCP on a randomly selected local port. The desktop WebAssembly build runs through Node.js, while the web extension starts the server in a browser worker. The `vscode-languageclient` package handles LSP communication.

## DAP extension

The [[Macro tracer]] uses the Debug Adapter Protocol (DAP). DAP sessions are routed through the language server and handled by separate session workers. Native server transport can use standard input/output or TCP; the web extension uses a worker transport.

## Additional implemented features

The extension adds VS Code-specific behavior alongside standard LSP features.

### Language detection

HLASM source files often have no file extension. The extension associates extensionless plaintext files with HLASM through these mechanisms:

- **Macro detection**: a first line matching the macro-definition pattern is recognized as HLASM, even when automatic content detection is disabled.
- **Configuration matching**: paths matching a program pattern in `pgm_conf.json` or a local library path in `proc_grps.json` are recognized as HLASM.
- **Automatic content detection**: when enabled, the extension scans plaintext files without an extension. It counts nonempty lines except lines beginning with `*` or `.*`, then scores lines matching a built-in instruction list or a naive continuation of a recognized line. Lines longer than 80 characters do not score. Detection succeeds when more than 40% of counted lines score. This setting is `hlasm.useAutodetection` and defaults to `false`.

Automatic content detection is a heuristic rather than a language parser, so it can produce false positives or negatives. The detection layers are shown below:

<img src="img/lang_detection.svg" alt="Language detection layers." />

### Continuation handling

HLASM source uses fixed-format columns by default, while an editor lets users type past those columns. When continuation handling is enabled, the extension provides commands to insert and remove continuation characters. It also adjusts the continuation character when common editing commands such as typing, deletion, cutting, and pasting change text before it.

These editing commands use fixed client-side defaults: the continuation column is index 71 and the continuation line begins with 15 blanks. They do not read per-file ICTL column settings. The analyzer separately honors ICTL layout when parsing source.

### Configuration code actions

When workspace configuration files or settings need attention, the extension offers `CodeLens` and quick-fix actions to create or open the relevant configuration. If neither workspace configuration file exists, it can offer to create both templates.

### HLASM semantic highlighting

The extension uses the LSP semantic-token request to obtain server-side highlighting. The server returns token types and ranges based on analyzed HLASM source.

<img src="img/semantic_tokens.svg" alt="Standard LSP semantic-token request and analysis flow." />

### Generated output and listings

The extension can open generated MNOTE/PUNCH output for an analyzed HLASM source file. It also recognizes supported assembler listing files and provides listing-specific navigation and outline features. These are separate paths: generated output comes from server-side analysis, while listing parsing and navigation are implemented in the extension. See [[Output and listings]] for details.
