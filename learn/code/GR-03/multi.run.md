```output
| lamps | one search from all lamps (cell visits) | a separate search from every lamp (cell visits) | ratio |
|---:|---:|---:|---:|
| 1 | 160000 | 160000 | 1.0 |
| 4 | 160000 | 640000 | 4.0 |
| 16 | 160000 | 2560000 | 16.0 |
| 64 | 160000 | 10240000 | 64.0 |
| 256 | 160000 | 40960000 | 256.0 |

The single search visits every cell once however many lamps there are. Separate searches repeat the whole grid for each lamp, so the work grows with the number of lamps.
```

Exit code: 0
