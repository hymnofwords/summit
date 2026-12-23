input: `3`, then graphs `3 2 / 1 2 / 2 3`, `2 1 / 1 1`, `4 0`

| graph | n | m | edges read | degree array after reading (positions 1..n) | largest | how many |
|---:|---:|---:|:---|:---|---:|---:|
| 1 | 3 | 2 | 1-2, 2-3 | 1 2 1 | 2 | 1 |
| 2 | 2 | 1 | 1-1 | 2 0 | 2 | 1 |
| 3 | 4 | 0 | none | 0 0 0 0 | 0 | 4 |

The loop 1-1 in graph 2 adds 2 to the degree of node 1. Every graph starts from a fresh array of zeros: nothing is left from the graph before it.
