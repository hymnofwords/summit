A 4 by 4 grid with blocked cells (2,2) and (3,3); the goal (4,4) is listed last.

| cell | all paths from start | subtract | first-hit count |
|:---:|:---:|:---|:---:|
| (2,2) | 2 | nothing before it | 2 |
| (3,3) | 6 | 2 x 2 | 2 |
| (4,4) | 20 | 2 x 6 and 2 x 2 | 4 |

4 paths avoid both blocked cells.
