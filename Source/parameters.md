---
version: 0.0.1
---

## model

+-------------------+--------+---------+-----+
| id                | type   | default | max |
+===================+========+=========+=====+
| projectName       | string |         | 256 |
| status            | string |         | 256 |
| footer            | string |         | 512 |
| isRunning         | bool   | 0       |     |
| exitCode          | int    | 0       |     |
| warningCount      | int    | 0       |     |
| errorCount        | int    | 0       |     |
| progress          | float  | -1.0    |     |
| closeWhenFinished | bool   | 0       |     |
+-------------------+--------+---------+-----+