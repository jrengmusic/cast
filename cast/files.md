## index

+---------+--------------+
| alias   | symbol       |
+=========+==============+
| @string | juce::String |
+---------+--------------+

## files

```
@brief File and directory names CAST reads and writes: manifest, help, banner, style files, stdin name, sync info.
```

+---------+---------------------+------------------------+-------------------------------------------+
| type    | name                | value                  | description                               |
+=========+=====================+========================+===========================================+
| @string | castDirectory       | `cast`                 | Sync style directory under a target root. |
| @string | castFormat          | `.cast-format`         | Style file name, searched first.          |
| @string | castFormatAlternate | `_cast-format`         | Style file name, searched second.         |
| @string | castHelp            | `HELP.frame`           | Rendered help text.                       |
| @string | castOutput          | `cast-output.md`       | Banner artwork source.                    |
| @string | screenErase         | `erase.frame`          | Screen erase sequence.                    |
| @string | standardInput       | `<stdin>`              | Stdin file name in a diagnostic.          |
| @string | panelLayout         | `PanelLayout.html`     | TUI panel layout file name.               |
| @string | parameters          | `parameters.md`        | TUI model parameter schema file name.     |
| @string | settings            | `settings.md`          | TUI keybinding config file name.          |
| @string | userModulesInfo     | `user-modules-info.md` | Sync root info file name.                 |
+---------+---------------------+------------------------+-------------------------------------------+
