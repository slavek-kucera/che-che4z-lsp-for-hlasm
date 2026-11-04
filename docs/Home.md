# Home

This project provides editor support and static analysis for IBM High Level Assembler (HLASM). It consists of a Visual Studio Code extension, a language server, and a C++ parser library.

The analyzer interprets HLASM source and its dependencies to provide diagnostics, semantic highlighting, navigation, completion, symbols, and other editor features. It also supports tracing macro and conditional-assembly processing through the Macro Tracer. It does not invoke the IBM assembler or produce object files.

The extension is available on the [Visual Studio Code Marketplace](https://marketplace.visualstudio.com/items?itemName=broadcomMFD.hlasm-language-support). This documentation describes the implementation and build process; user documentation is available from the Marketplace listing.

## Contents

[[HLASM overview]] introduces the language concepts needed to follow the processing flow. [[Architecture overview]] summarizes the project components and their relationships. The [[language server]] handles protocol communication, and the [[workspace manager]] coordinates files, dependencies, configuration, and analysis. The [[analyzer]] and its subcomponents process HLASM source. The [[Macro tracer]] describes debugging support, while the [[Extension|VS Code extension]] covers editor integration. See [[Build instructions]] to build the project.
