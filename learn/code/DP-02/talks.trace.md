Talks (start, end, profit) sorted by end time, with a gap of 1 minute between talks. `before` is the number of talks in the sorted list that end at or before (start - gap).

| i | talk | before | skip it: best[i-1] | take it: best[before] + profit | best[i] |
|:---:|:---|:---:|:---:|:---:|:---:|
| 1 | 9 to 11, profit 3 | 0 | 0 | 0 + 3 = 3 | 3 |
| 2 | 9 to 12, profit 6 | 0 | 3 | 0 + 6 = 6 | 6 |
| 3 | 10 to 14, profit 8 | 0 | 6 | 0 + 8 = 8 | 8 |
| 4 | 13 to 16, profit 5 | 2 | 8 | 6 + 5 = 11 | 11 |
| 5 | 15 to 19, profit 9 | 3 | 11 | 8 + 9 = 17 | 17 |
| 6 | 17 to 20, profit 4 | 4 | 17 | 11 + 4 = 15 | 17 |

The best total profit is 17.
