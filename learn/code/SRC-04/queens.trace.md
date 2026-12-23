Ways to place n queens:

| n | solutions | calls of place() | n! rows-and-columns candidates |
|---:|---:|---:|---:|
| 1 | 1 | 2 | 1 |
| 2 | 0 | 3 | 2 |
| 3 | 0 | 6 | 6 |
| 4 | 2 | 17 | 24 |
| 5 | 10 | 54 | 120 |
| 6 | 4 | 153 | 720 |
| 7 | 40 | 552 | 5040 |
| 8 | 92 | 2057 | 40320 |
| 9 | 352 | 8394 | 362880 |
| 10 | 724 | 35539 | 3628800 |

First solutions in row order (the number is the column of the queen in each row):

| n | first solution |
|---:|---|
| 1 | 0  |
| 2 | none |
| 3 | none |
| 4 | 1 3 0 2  |
| 5 | 0 2 4 1 3  |
| 6 | 1 3 5 0 2 4  |
| 8 | 0 4 7 5 2 6 1 3  |

For 4 queens the board is

    .Q..
    ...Q
    Q...
    ..Q.

The array search, the bit-mask search and the permutation check agree on every board size they all cover.
