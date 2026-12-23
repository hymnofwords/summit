| strip | ones | fewest moves |
|---|---:|---:|
| 0110 | 2 | 1 |
| 1001 | 2 | 3 |
| 10101 | 3 | impossible |
| 0101001 | 3 | impossible |
| 0101101 | 4 | 4 |
| 111111 | 6 | 3 |
| 100000001 | 2 | 8 |

8 by 8 board with two opposite corners removed: 30 cells of one colour and 32 of the other, so no domino tiling exists.

The strip "...##." has 2 and 2 cells of the two colours, yet tiling it is impossible: balanced colours are necessary but not enough.

| n | m | a | b | n*a = m*b | can exist |
|---:|---:|---:|---:|:-:|:-:|
| 4 | 6 | 3 | 2 | yes | yes |
| 3 | 5 | 2 | 1 | no | no |
| 2 | 4 | 2 | 1 | yes | yes |
| 3 | 3 | 3 | 3 | yes | yes |
| 3 | 3 | 4 | 4 | yes | no |

The flip formula matched a full search on 2000 random strips, the counting test matched brute force on every grid up to 16 cells, and unbalanced boards were never tileable.
