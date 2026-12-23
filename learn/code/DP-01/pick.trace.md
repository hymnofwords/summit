numbers: 2 7 9 3 1 8

| i | number i | skip it: best[i-1] | take it: number + best[i-2] | best[i] |
|---:|---:|---:|---:|---:|
| 0 | - | - | - | 0 |
| 1 | 2 | 0 | 2 | 2 |
| 2 | 7 | 2 | 7 | 7 |
| 3 | 9 | 7 | 11 | 11 |
| 4 | 3 | 11 | 10 | 11 |
| 5 | 1 | 11 | 12 | 12 |
| 6 | 8 | 12 | 19 | 19 |

Answer best[6] = 19. Walk back to see what was taken: number 1 (2), number 3 (9), number 6 (8).
