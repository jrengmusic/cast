## identity

| key | value | boundary |
| --- | ----- | -------- |
| namespace | Dst | plain |
| filePrefix | dst | plain |
| macroPrefix | DST | plain |

## modules

| name | class |
| ---- | ----- |
| core | kernel |

## submodule

| module | path | class |
| ------ | ---- | ----- |
| core | core/a.txt | kernel |
| core | core/sub/deep/b.txt | kernel |
| core | core/bin.dat | kernel |
| core | core/notes.md | kernel |
| core | core/crlf.txt | kernel |

## region

| begin | end |
| ----- | --- |
| BEGIN GEN | END GEN |

## ignore

| value |
| ----- |
| *.tmp |
