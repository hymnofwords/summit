The grid:

| row | c0 | c1 | c2 | c3 |
|---:|---:|---:|---:|---:|
| r0 | 3 | 1 | 4 | 1 |
| r1 | 5 | 9 | 2 | 6 |
| r2 | 5 | 3 | 5 | 8 |

The table `pre` (row 0 and column 0 are the zero border):

| pre | j=0 | j=1 | j=2 | j=3 | j=4 |
|---:|---:|---:|---:|---:|---:|
| i=0 | 0 | 0 | 0 | 0 | 0 |
| i=1 | 0 | 3 | 4 | 8 | 9 |
| i=2 | 0 | 8 | 18 | 24 | 31 |
| i=3 | 0 | 13 | 26 | 37 | 52 |

The rectangle in rows 1..2 and columns 1..3:

- big corner `pre[3][4]` = 52
- strip above `pre[1][4]` = 9
- strip on the left `pre[3][1]` = 13
- corner counted twice `pre[1][1]` = 3

Sum = 52 - 9 - 13 + 3 = 33.
Adding the six cells directly also gives 33.
