```output
| shape (n = 200000) | depth of the deepest town | stack needed at 48 bytes a frame | fits a 1 MB stack? |
|:---|---:|---:|:---|
| one long chain | 199999 | 9.16 MB | no |
| complete binary tree | 17 | 0.00 MB | yes |
| star | 1 | 0.00 MB | yes |
| random: any earlier town | 26 | 0.00 MB | yes |
| random: one of the last 3 towns | 99980 | 4.58 MB | no |
| random: one of the last 100 towns | 4008 | 0.18 MB | yes |
| a chain for half the towns, then random | 100001 | 4.58 MB | no |
```

Exit code: 0
