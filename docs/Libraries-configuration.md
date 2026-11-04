# Library and program configuration

Workspace configuration is read from `.hlasmplugin/proc_grps.json` and `.hlasmplugin/pgm_conf.json`. VS Code settings can also provide `hlasm.proc_grps` and `hlasm.pgm_conf`; the extension exposes configuration creation and diagnostics for the workspace files.

## Processor groups

`proc_grps.json` contains a `pgroups` array. Each group has a `name` and `libs` list. Library entries can be local folder paths, mainframe dataset entries, or Endevor locations. Local library entries may be strings or objects with a `path`, plus options such as optional availability, macro extensions, and alternate-root resolution. Processor-group settings can also include assembler options, preprocessors, and external functions. See `clients/vscode-hlasmplugin/schema/proc_grps.schema.json` and `processor_group.schema.json` for the supported shape.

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

`pgm_conf.json` contains a `pgms` array mapping program names or wildcard patterns to processor groups. Entries may include per-program assembler options. The schema also supports `diagnosticsSuppressLimit` for files without a matching program configuration.

```json
{
  "pgms": [
    { "program": "source_code", "pgroup": "GROUP1" },
    { "program": "src/*.asm", "pgroup": "GROUP1" }
  ]
}
```

`alwaysRecognize` in `pgm_conf.json` is deprecated. Program and processor-group files are recognized from their configuration; use file extensions and the current extension language-detection settings for other files. The schemas in the extension package are the definitive reference for configuration properties.
