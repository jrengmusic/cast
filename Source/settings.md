---
version: 0.0.1
---

This file is written with the default values on the first interactive TUI run of cast. Edit a value to change keybindings; cast reloads this file automatically when it changes, falling back to defaults if invalid.

## preferences

+---------------------+------+-------+----------------------------------------------------------+
| key                 | type | value | description                                              |
+=====================+======+=======+==========================================================+
| close when finished | bool | false | Close console automatically when a run finishes cleanly. |
+---------------------+------+-------+----------------------------------------------------------+

## keys

+--------+--------+--------+--------------------------------+
| key    | type   | value  | description                    |
+========+========+========+================================+
| quit   | string | q      | Quit cast.                     |
| rerun  | string | r      | Re-run manifest and toolchain. |
| cancel | string | ctrl+c | Cancel running command.        |
+--------+--------+--------+--------------------------------+
