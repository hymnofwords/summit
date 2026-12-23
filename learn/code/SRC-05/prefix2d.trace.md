The grid (1 = flower):

| row | 1 | 2 | 3 | 4 | 5 |
|---:|:-:|:-:|:-:|:-:|:-:|
| 1 | 1 | 0 | 1 | 1 | 0 |
| 2 | 0 | 1 | 1 | 0 | 0 |
| 3 | 1 | 1 | 0 | 1 | 1 |
| 4 | 0 | 0 | 1 | 0 | 1 |

The prefix table pre[i][j] (flowers in the top-left i x j rectangle):

| i \ j | 0 | 1 | 2 | 3 | 4 | 5 |
|---:|---:|---:|---:|---:|---:|---:|
| 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 1 | 0 | 1 | 1 | 2 | 3 | 3 |
| 2 | 0 | 1 | 2 | 4 | 5 | 5 |
| 3 | 0 | 2 | 4 | 6 | 8 | 9 |
| 4 | 0 | 2 | 4 | 7 | 9 | 11 |

The 2 x 2 square with bottom-right corner at row 3, column 4 (rows 2-3, columns 3-4):

pre[3][4] - pre[1][4] - pre[3][2] + pre[1][2] = 8 - 3 - 4 + 1 = 2
