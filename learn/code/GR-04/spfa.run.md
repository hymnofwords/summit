```output
Part 1: random graphs, potentials make some roads negative but never a cycle. Averages over 200 graphs.

| towns | roads | Bellman-Ford rounds | Bellman-Ford attempts | SPFA attempts | same answers |
|---:|---:|---:|---:|---:|:---|
| 100 | 300 | 6.3 | 1886 | 346 | yes |
| 1000 | 3000 | 9.8 | 29370 | 4349 | yes |
| 1000 | 20000 | 14.3 | 285900 | 65106 | yes |
| 5000 | 15000 | 11.9 | 178425 | 23038 | yes |

Part 2: a path 1 > 2 > ... > n with every road costing 1, roads listed from the far end.

| towns | Bellman-Ford rounds | Bellman-Ford attempts | SPFA attempts |
|---:|---:|---:|---:|
| 10 | 10 | 90 | 9 |
| 100 | 100 | 9900 | 99 |
| 1000 | 1000 | 999000 | 999 |
```

Exit code: 0
