Longest stretch with at most 2 zeros in 1 1 0 1 1 1 0 0 1 1 0 1:

| r | a[r] | zeros in window | l after shrinking | window length | best so far |
|---:|---:|---:|---:|---:|---:|
| 0 | 1 | 0 | 0 | 1 | 1 |
| 1 | 1 | 0 | 0 | 2 | 2 |
| 2 | 0 | 1 | 0 | 3 | 3 |
| 3 | 1 | 1 | 0 | 4 | 4 |
| 4 | 1 | 1 | 0 | 5 | 5 |
| 5 | 1 | 1 | 0 | 6 | 6 |
| 6 | 0 | 2 | 0 | 7 | 7 |
| 7 | 0 | 2 | 3 | 5 | 7 |
| 8 | 1 | 2 | 3 | 6 | 7 |
| 9 | 1 | 2 | 3 | 7 | 7 |
| 10 | 0 | 2 | 7 | 4 | 7 |
| 11 | 1 | 2 | 7 | 5 | 7 |

Shortest stretch of rainfall 4 1 6 2 7 3 5 with total at least 12:

| r | sum after adding | action |
|---:|---:|---|
| 0 | 4 | grow |
| 1 | 5 | grow |
| 2 | 11 | grow |
| 3 | 13 | good, length 4, drop a[0] |
| 4 | 16 | good, length 4, drop a[1]; good, length 3, drop a[2] |
| 5 | 12 | good, length 3, drop a[3] |
| 6 | 15 | good, length 3, drop a[4] |

No stretch reaches 100: answer 0.

Stretches of 5 6 4 9 10 3 4 8 where largest minus smallest is at most 3:

| r | a[r] | first good l | stretches ending at r | total so far |
|---:|---:|---:|---:|---:|
| 0 | 5 | 0 | 1 | 1 |
| 1 | 6 | 0 | 2 | 3 |
| 2 | 4 | 0 | 3 | 6 |
| 3 | 9 | 3 | 1 | 7 |
| 4 | 10 | 3 | 2 | 9 |
| 5 | 3 | 5 | 1 | 10 |
| 6 | 4 | 5 | 2 | 12 |
| 7 | 8 | 7 | 1 | 13 |

Longest: 3, number of stretches: 13.

Windows of 3 days with total at least 15 in 3 8 2 9 4 7 1 6: 3.

All four routines matched double loops on 3000 random arrays.
