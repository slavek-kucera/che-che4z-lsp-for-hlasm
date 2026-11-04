# Extension

The frontend of the project is implemented as an extension to a modern IDE instead of creating a completely new GUI. This approach has the advantage of providing a familiar environment and workflow that the developers are used to.

There are several IDEs that currently (natively) support LSP, such as *Eclipse Che* and *Eclipse IDE*, *vim8*, *Visual Studio* and *Visual Studio Code* and many more. Others, for example *IntelliJ*, have plugins which add the support for LSP.

Our IDE choice is *Visual Studio Code*, due to its popularity and lightweight design. Conveniently, *Theia*, a web-based IDE, supports VSCode extensions, therefore our plugin works with *Theia* as well.

## Standard LSP Extension

The core of the extension is an activation event which starts the plugin for VSCode.

Upon activation, the *Language Client* and *[[Language server]]* are started as child processes of VSCode and a pipe is open for their communication. The LSP communication and its features are handled by the *vscodelc* package.

To be independent of pipes, we have added an option to use TCP, which assigns a random free port for TCP communication.

## DAP Extension

The [*Macro Tracer*](https://github.com/eclipse-che4z/che-che4z-lsp-for-hlasm/wiki/Macro-tracer) is implemented using DAP, which VS Code supports. DAP sessions are routed through the language server and handled by separate session workers. Native server transport can use standard I/O or TCP; WebAssembly uses its web transport.

## Additional Implemented Features

To simplify the work with HLASM in modern editors, several features are added to the extension. These additions are specific to Visual Studio Code (and Theia) and are not a part of the LSP specification.

### Language Detection

The usual workflow with the extension begins with downloading HLASM source code from a mainframe. Typically, these files will not have any file extension and even if they do, they might differ across various products.

To cope with this problem, there are several mechanisms that help the user to recognize the file as HLASM automatically:

- **Macro Detection**  
A plaintext file without an extension whose first line matches the macro-definition pattern is recognized as HLASM.

- **Configuration Files Detection**  
Every file either defined as a program or as a part of a processor group is recognized as HLASM.

- **Wildcards**  
Program patterns in `pgm_conf.json` associate open-code files with processor groups. The `alwaysRecognize` setting is deprecated.

- **Automatic Language Detection**  
    Whenever a user opens a file, its contents are scanned line by line. If the file has a sufficient ratio of HLASM lines to all lines, it is considered to be HLASM.

    Automatic detection applies only to plaintext files without an extension and can be disabled with the `useAutodetection` setting. It counts nonempty, non-comment lines and recognizes lines matching a built-in instruction list or continuing a recognized line; lines longer than 80 characters do not score. Detection succeeds when more than 40% of counted lines score. This heuristic is not a language parser and can produce false positives or negatives.

All detection layers are visualized in the following picture:

<img src="img/lang_detection.svg" alt="Language Detection layers." />

### Continuation Handling

Due to historical reasons, HLASM has a limitation of 80 characters per line. Modern languages do not enforce such restrictions and therefore IDEs such as VSCode allow the user to extend their lines freely. This causes 2 major inconveniences.

Firstly, the user must add the continuation character on a specific column manually. Secondly, each time the user types in between the continuation character and the instruction/parameters, the continuation character is pushed from its requisite position and needs to be moved back, again manually.

To improve this behavior, the extension offers an option to activate *Continuation Handling*.

The first problem is solved by adding two editor commands *insertContinuation* and *deleteContinuation*, which, when invoked, insert/delete the continuation character at its correct position.

To improve the second problem, the option overrides standard VSCode commands commonly used when working in the editor such as *type*, *deleteLeft*, *deleteRight*, *cut* and *paste*. They offset the continuation character by removing/adding whitespaces in front of it.

### Configuration Prompt

If a workspace contains a HLASM file, but does not have the configuration files set, the user is prompted to create them. The warning message also offers an option to create templates for them.

### HLASM Semantic Highlighting

To highlight HLASM code, a semantic (server-side) approach is desired. Due to the multi-layered nature of the language, specific parts of the code commonly cannot be properly highlighted unless a previous part was completely processed (parameters for instructions, skipped code thanks to code generation, defined macros, continuations, etc.)

The extension uses the LSP semantic-token request to obtain server-side highlighting. The server returns token types and ranges based on the analyzed HLASM source.

Continuation handling uses the source layout information produced by analysis, including the configured begin, continuation, and continue columns (which can be changed by ICTL). The client uses this information when applying continuation-aware editor commands.

### Generated Output and Listings

The extension can open generated MNOTE/PUNCH output for an analyzed HLASM source file. It also recognizes supported assembler listing files and provides listing-specific navigation and outline features. These are separate paths: generated output comes from server-side analysis, while listing parsing and navigation are implemented in the extension. See [[Output and listings]] for details.
