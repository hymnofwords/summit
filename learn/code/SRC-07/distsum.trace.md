| call | next | left | need | reachable sums | decision |
|---:|---:|---:|---:|:---:|---|
| 1 | 1 | 3 | 10 | 6..15 | go on |
| 2 |   2 | 2 | 9 | 5..11 | go on |
| 3 |     3 | 1 | 7 | 3..6 | cut: 7 is outside 3..6 |
| 4 |     4 | 1 | 6 | 4..6 | go on |
| 5 |       5 | 0 | 2 | 0..0 | wrong sum |
| 6 |       6 | 0 | 1 | 0..0 | wrong sum |
| 7 |       7 | 0 | 0 | 0..0 | a set is complete: counts |
| 8 |     5 | 1 | 5 | 5..6 | go on |
| 9 |       6 | 0 | 0 | 0..0 | a set is complete: counts |
| 10 |       7 | 0 | -1 | 0..0 | wrong sum |
| 11 |     6 | 1 | 4 | 6..6 | cut: 4 is outside 6..6 |
| 12 |   3 | 2 | 8 | 7..11 | go on |
| 13 |     4 | 1 | 5 | 4..6 | go on |
| 14 |       5 | 0 | 1 | 0..0 | wrong sum |
| 15 |       6 | 0 | 0 | 0..0 | a set is complete: counts |
| 16 |       7 | 0 | -1 | 0..0 | wrong sum |
| 17 |     5 | 1 | 4 | 5..6 | cut: 4 is outside 5..6 |
| 18 |     6 | 1 | 3 | 6..6 | cut: 3 is outside 6..6 |
| 19 |   4 | 2 | 7 | 9..11 | cut: 7 is outside 9..11 |
| 20 |   5 | 2 | 6 | 11..11 | cut: 6 is outside 11..11 |

3 sets, found with 20 calls
