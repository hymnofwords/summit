Walls at positions 0, 2, 4, 7, 10 (wall numbers 0 to 4). cost[i][j] = cheapest way to make all the cuts strictly between wall i and wall j.

| piece | length | first cut at | cost of the two parts | cost[i][j] |
|:---:|:---:|:---:|:---:|:---:|
| 0..2 (0 to 4) | 4 | at 2: 0+0=0 | best 0 at 2 | **4** |
| 1..3 (2 to 7) | 5 | at 4: 0+0=0 | best 0 at 4 | **5** |
| 2..4 (4 to 10) | 6 | at 7: 0+0=0 | best 0 at 7 | **6** |
| 0..3 (0 to 7) | 7 | at 2: 0+5=5; at 4: 4+0=4 | best 4 at 4 | **11** |
| 1..4 (2 to 10) | 8 | at 4: 0+6=6; at 7: 5+0=5 | best 5 at 7 | **13** |
| 0..4 (0 to 10) | 10 | at 2: 0+13=13; at 4: 4+6=10; at 7: 11+0=11 | best 10 at 4 | **20** |

Answer: 20. The best order of cuts, read from the choices:

- cut at 4 the piece from 0 to 10 (cost 10)
-   cut at 2 the piece from 0 to 4 (cost 4)
-   cut at 7 the piece from 4 to 10 (cost 6)
