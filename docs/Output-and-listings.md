# Generated output and assembler listings

The extension supports two separate kinds of output: generated MNOTE/PUNCH text from analyzing an open HLASM source file, and language features for assembler listing files.

## Generated MNOTE and PUNCH output

During analysis, the workspace stores MNOTE and PUNCH lines produced for each open source file. The VS Code command **Show Generated Output** opens a read-only virtual document beside the source. It can show both kinds of output, MNOTE only, or PUNCH only. MNOTE lines include their level as a three-digit prefix; PUNCH lines are shown as text.

The output document retrieves the latest results from the language server. When reanalysis changes the output, the server notifies the client and an already open output document refreshes. This is generated analysis output, not a build or assembler listing produced by an external assembler.

## Assembler listing files

Files with the `.listing` or `.lst` extension use the `hlasm-listing` language mode. The extension has grammar variants for general and Endevor listings, with short and long object-code columns. It parses supported listing layouts client-side and provides syntax highlighting, listing diagnostics, document outlines, symbol navigation, references, and hover information. Symbol navigation uses the symbol cross-reference data in the listing; it does not query the language server's analysis of the original source.

The outline includes sections found in a listing, such as the option summary, external symbol dictionary, object code, relocation dictionary, symbol cross-references, macro and COPY summary, DSECT cross-reference, using map, register cross-reference, and assembler summary. A separate **Offsets** outline shows object-code addresses and, where identified, offsets within a control section. Listings with multiple listing sections appear as separate outline roots.

Listing support is intended for the listing formats recognized by the extension's listing parser. It does not assemble source or generate a listing. See [[Extension]] for the client-side role and [[Language server]] for the server's analysis role.
