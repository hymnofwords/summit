Longest block with sum at most 7 in 2 1 3 4 1 1.

| r | a[r] | l after shrinking | sum | length | best | pointer moves so far |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 0 | 2 | 0 | 2 | 1 | 1 | 1 |
| 1 | 1 | 0 | 3 | 2 | 2 | 2 |
| 2 | 3 | 0 | 6 | 3 | 3 | 3 |
| 3 | 4 | 2 | 7 | 2 | 3 | 6 |
| 4 | 1 | 3 | 5 | 2 | 3 | 8 |
| 5 | 1 | 3 | 6 | 3 | 3 | 9 |

9 pointer moves, never more than 2 x 6 = 12.
