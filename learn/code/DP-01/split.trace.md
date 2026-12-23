numbers: 4 1 2 3, prefix sums: 0 4 5 7 10

cost[j][i] = smallest cost of cutting the first i numbers into exactly j blocks (- = impossible)

| j \ i | 1 | 2 | 3 | 4 |
|---:|---:|---:|---:|---:|
| 1 | 16 | 25 | 49 | 100 |
| 2 | - | 17 | 25 | 50 |
| 3 | - | - | 21 | 34 |

Example cell cost[2][4]: last block 3 -> cost[1][3] + 3^2 = 49 + 9 = 58; last block 2 3 -> cost[1][2] + 5^2 = 25 + 25 = 50; last block 1 2 3 -> cost[1][1] + 6^2 = 16 + 36 = 52. The smallest is 50.
With 3 blocks the answer is cost[3][4] = 34.
