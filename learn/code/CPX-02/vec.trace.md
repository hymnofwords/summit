Nine pushes into an array that doubles when full.

| push | capacity before | elements copied | capacity after | total copies |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 1 | 0 | 1 | 0 |
| 2 | 1 | 1 | 2 | 1 |
| 3 | 2 | 2 | 4 | 3 |
| 4 | 4 | 0 | 4 | 3 |
| 5 | 4 | 4 | 8 | 7 |
| 6 | 8 | 0 | 8 | 7 |
| 7 | 8 | 0 | 8 | 7 |
| 8 | 8 | 0 | 8 | 7 |
| 9 | 8 | 8 | 16 | 15 |

15 copies for 9 pushes, below 2 x 9 = 18.
