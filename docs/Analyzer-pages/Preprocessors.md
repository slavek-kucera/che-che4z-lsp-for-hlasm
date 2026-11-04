# Preprocessors

Processor groups can configure preprocessor passes for open code. The current passes are `DB2`, `CICS`, and `ENDEVOR`. A pass transforms the source document before regular HLASM statement processing reaches the generated section. If more than one pass is configured, they run in the order listed in `proc_grps.json`; each pass receives the document produced by the previous pass.

Preprocessor output is analyzed as generated source. The `opencode_provider` registers generated text as a virtual file and processes it through a nested parser using COPY-like dependency processing. Preprocessor statements and included members are retained as analysis information, and the preprocessor can report diagnostics and source information. This lets the rest of analysis process generated HLASM while keeping the generated content distinct from the user's original file.

## Configuration

The `preprocessor` property on a processor group accepts one entry or an array of entries. An entry can be a name or an object with a `name` and `options`. The extension schema in `clients/vscode-hlasmplugin/schema/preprocessor_entry.schema.json` defines the supported JSON shape.

```json
{
  "name": "DB2",
  "options": {
    "version": "ACCT-2.4.1",
    "conditional": true
  }
}
```

`DB2` supports a package `version` string and a `conditional` flag. When enabled, `DB2` modifications are applied only if SQL statements are present. The default version is empty and `conditional` defaults to `false`.

`CICS` accepts an array of option strings. The recognized flags are `PROLOG`, `NOPROLOG`, `EPILOG`, `NOEPILOG`, `LEASM`, and `NOLEASM`. Prolog and epilog generation are enabled by default; `LEASM` is disabled by default. For example:

```json
{
  "name": "CICS",
  "options": ["NOPROLOG", "NOEPILOG", "LEASM"]
}
```

`ENDEVOR` accepts a name entry and has no per-preprocessor options in the current configuration schema:

```json
{ "name": "ENDEVOR" }
```

For example, a processor group can run DB2 followed by CICS:

```json
{
  "name": "APP",
  "libs": ["copybooks/"],
  "preprocessor": [
    { "name": "DB2", "options": { "version": "ACCT-2.4.1" } },
    { "name": "CICS", "options": ["NOPROLOG"] }
  ]
}
```

See [[Libraries configuration]] and [[Analyzer]] for the surrounding configuration and analysis flow.
