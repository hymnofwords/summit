ends[s][p] = ordered sequences adding up to s whose last part is p. Rule: ends[s][p] = total[s-p] - ends[s-p][p].

| s | last part 1 | last part 2 | last part 3 | total[s] |
|---:|---:|---:|---:|---:|
| 0 | - | - | - | 1 |
| 1 | 1 | 0 | 0 | 1 |
| 2 | 0 | 1 | 0 | 1 |
| 3 | 1 | 1 | 1 | 3 |
| 4 | 2 | 0 | 1 | 3 |
| 5 | 1 | 2 | 1 | 4 |
| 6 | 3 | 3 | 2 | 8 |

All ordered sequences for s = 4: [1 2 1] [1 3] [3 1]

Sums of 6 into different parts when order does not matter:  {1 + 2 + 3} {1 + 5} {2 + 4} {6}
