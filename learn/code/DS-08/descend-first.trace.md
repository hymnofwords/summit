| Visit | Node | Covers | Max | What happens | Returns |
|---:|---:|---|---:|---|---:|
| 1 | 1 | [0, 7] | 26 | could hold it: try the left half first | |
| 2 | 2 | [0, 3] | 26 | could hold it: try the left half first | |
| 3 | 4 | [0, 1] | 26 | could hold it: try the left half first | |
| 4 | 8 | [0, 0] | 26 | all before p = 1: give up here | −1 |
| 5 | 9 | [1, 1] | 18 | 18 < 24: nothing big enough | −1 |
| 6 | 5 | [2, 3] | 21 | 21 < 24: nothing big enough | −1 |
| 7 | 3 | [4, 7] | 25 | could hold it: try the left half first | |
| 8 | 6 | [4, 5] | 24 | could hold it: try the left half first | |
| 9 | 12 | [4, 4] | 17 | 17 < 24: nothing big enough | −1 |
| 10 | 13 | [5, 5] | 24 | a leaf that passes both tests | 5 |

first(24, from 1) = 5, after 10 visits. Check by scanning from index 1: 5.
