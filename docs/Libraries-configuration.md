# Library and program configuration

Workspace configuration is read from `.hlasmplugin/proc_grps.json` and `.hlasmplugin/pgm_conf.json`. VS Code settings can also provide `hlasm.proc_grps` and `hlasm.pgm_conf`; the extension exposes configuration creation and diagnostics for the workspace files.

## Configuration precedence and refresh

For each configuration, the workspace manager first looks for its `.hlasmplugin` file. The matching VS Code setting is used only when that file is not found. A present file takes precedence even if it contains invalid JSON or values: the invalid file produces a configuration diagnostic, and the setting is not used as a fallback. The same precedence applies independently to processor groups and program configuration.

Changes to VS Code settings and configuration files cause the workspace configuration to be reloaded through the workspace manager. After a configuration reload succeeds, open files are marked for analysis again so that processor-group selection, assembler options, preprocessors, and library resolution use the new values. Configuration diagnostics are updated as part of that refresh. A failed parse is reported; only a successful reload marks all open files for reparsing.

See [[Preprocessors]] for current preprocessor passes and their options, and [[External source integration]] for how non-local libraries are accessed.

## Processor groups

`proc_grps.json` contains a `pgroups` array. Each group has a `name` and `libs` list. Library entries can be local folder paths, mainframe dataset entries, or Endevor locations. Local library entries may be strings or objects with a `path`, plus options such as optional availability, macro extensions, and alternate-root resolution. Processor-group settings can also include assembler options, preprocessors, and external functions. See `clients/vscode-hlasmplugin/schema/proc_grps.schema.json` and `clients/vscode-hlasmplugin/schema/processor_group.schema.json` for the supported shape.

Example using local folders:

```json
{
  "pgroups": [
    {
      "name": "GROUP1",
      "libs": ["macros/", "copybooks/"]
    }
  ]
}
```

## Program configuration

`pgm_conf.json` contains a `pgms` array mapping program names or wildcard patterns to processor groups. Entries use the `program` and `pgroup` properties and may include per-program assembler `options`. The schema also supports `diagnosticsSuppressLimit` for files without a matching program configuration.

```json
{
  "pgms": [
    { "program": "source_code", "pgroup": "GROUP1" },
    { "program": "src/*.asm", "pgroup": "GROUP1" }
  ]
}
```

`alwaysRecognize` in `pgm_conf.json` is deprecated. For extensionless plaintext files, program patterns and local library paths can drive client-side recognition; content-based detection is opt-in through `hlasm.useAutodetection` and defaults to `false`. Files with recognized extensions use the extension's language associations. The schemas in the extension package are the definitive reference for configuration properties.
