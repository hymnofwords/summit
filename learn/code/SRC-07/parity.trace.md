target T at row 2, column 3; a walk of L = 7 moves starts at row 0, column 0

| after | standing on | moves left | distance to T | enough moves? | verdict |
|---:|:---:|---:|---:|:---:|---|
| 0 | (0,0) | 7 | 5 | yes | keep going |
| 1 | (0,1) | 6 | 4 | yes | keep going |
| 2 | (1,1) | 5 | 3 | yes | keep going |
| 2 | (0,2) | 5 | 3 | yes | keep going |
| 2 | (2,0) | 5 | 3 | yes | keep going |
| 4 | (0,4) | 3 | 3 | yes | keep going |
| 4 | (4,0) | 3 | 5 | no | cut |
| 6 | (1,3) | 1 | 1 | yes | keep going |
| 7 | (2,3) | 0 | 0 | yes | keep going |

Parity. From the start the distance is 5. With L = 7 the difference 7 - 5 = 2 is even: a walk may exist. With L = 6 the difference is 1, which is odd, so no walk of exactly 6 moves can end on T, and the search can stop before the first move.
