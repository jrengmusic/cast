## files

```
@brief File and directory names CAST reads and writes: manifest, help, banner, style files, stdin name, sync info.
```

+---------------------+------------------------+-------------------------------------------+
| name                | value                  | description                               |
+=====================+========================+===========================================+
| castDirectory       | `cast`                 | Sync style directory under a target root. |
| castFormat          | `.cast-format`         | Style file name, searched first.          |
| castFormatAlternate | `_cast-format`         | Style file name, searched second.         |
| castHelp            | `HELP.frame`           | Rendered help text.                       |
| castOutput          | `cast-output.md`       | Banner artwork source.                    |
| standardInput       | `<stdin>`              | Stdin file name in a diagnostic.          |
| parameters          | `parameters.md`        | TUI model parameter schema file name.     |
| settings            | `settings.md`          | TUI keybinding config file name.          |
| userModulesInfo     | `user-modules-info.md` | Sync root info file name.                 |
+---------------------+------------------------+-------------------------------------------+
