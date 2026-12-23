Number of grids with exactly k marks in every row and column:

| n | k = 1 | k = 2 |
|---:|---:|---:|
| 1 | 1 | 0 |
| 2 | 2 | 1 |
| 3 | 6 | 6 |
| 4 | 24 | 90 |
| 5 | 120 | 2040 |

The smallest grids (rows compared as text):

n = 2, k = 2: 11 11

n = 3, k = 2: 011 101 110

n = 4, k = 2: 0011 0011 1100 1100

The row-by-row search matched a count over all 2^(n*n) grids for every n up to 4 and every k, and the smallest grids pass the checker.
