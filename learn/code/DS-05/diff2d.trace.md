The difference table after the twelve writes (rows 1..5, columns 1..6; the last row and column are spares):

| | c1 | c2 | c3 | c4 | c5 | c6 |
|---|---:|---:|---:|---:|---:|---:|
| r1 | 1 | 0 | 0 | 0 | -1 | 0 |
| r2 | 0 | 1 | 0 | 0 | 0 | -1 |
| r3 | 1 | 0 | -1 | 0 | 0 | 0 |
| r4 | -1 | 0 | 0 | 0 | 1 | 0 |
| r5 | -1 | -1 | 1 | 0 | 0 | 1 |

After the 2D running total, every cell holds the number of sheets over it:

| | c1 | c2 | c3 | c4 | c5 |
|---|---:|---:|---:|---:|---:|
| r1 | 1 | 1 | 1 | 1 | 0 |
| r2 | 1 | 2 | 2 | 2 | 1 |
| r3 | 2 | 3 | 2 | 2 | 1 |
| r4 | 1 | 2 | 1 | 1 | 1 |

Cells covered by at least two sheets: 8.
