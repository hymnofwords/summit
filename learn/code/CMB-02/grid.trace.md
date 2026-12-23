A 3 by 4 grid with blocked cells (1,3) and (2,2). Each cell shows the number of right/down paths reaching it.

| row | col 1 | col 2 | col 3 | col 4 |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 1 | 1 | X | 0 |
| 2 | 1 | X | 0 | 0 |
| 3 | 1 | 1 | 1 | 1 |

Inclusion-exclusion by first blocked cell: all paths C(5,2) = 10. First blocked (1,3): 1 path to it, then 3 to the goal, 3 bad. First blocked (2,2): 2 paths to it, then 3 to the goal, 6 bad. 10 - 3 - 6 = 1.
