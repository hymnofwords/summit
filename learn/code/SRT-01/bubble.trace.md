start: 4 7 1 9 3 5 2, inversions: 12

| round | row after the round | swaps so far |
|---:|---|---:|
| 1 | 4 1 7 3 5 2 9 | 4 |
| 2 | 1 4 3 5 2 7 9 | 8 |
| 3 | 1 3 4 2 5 7 9 | 10 |
| 4 | 1 3 2 4 5 7 9 | 11 |
| 5 | 1 2 3 4 5 7 9 | 12 |
| 6 | 1 2 3 4 5 7 9 | 12 |

total swaps: 12 = the number of inversions
swaps equal inversions on 500 random small arrays (with repeated values)

| n | order of the input | swaps | most swaps possible, n(n-1)/2 |
|---:|---|---:|---:|
| 10 | sorted | 0 | 45 |
| 10 | reversed | 45 | 45 |
| 10 | shuffled | 28 | 45 |
| 100 | sorted | 0 | 4950 |
| 100 | reversed | 4950 | 4950 |
| 100 | shuffled | 2658 | 4950 |
| 1000 | sorted | 0 | 499500 |
| 1000 | reversed | 499500 | 499500 |
| 1000 | shuffled | 251251 | 499500 |
