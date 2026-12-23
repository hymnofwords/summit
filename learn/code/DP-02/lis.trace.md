Sequence: 5 2 8 6 3 6 9 7. `tails[k]` is the smallest possible last value of an increasing subsequence with k + 1 numbers.

| number | where it goes (lower_bound) | tails after | length so far |
|:---:|:---|:---|:---:|
| 5 | after the end: the list grows | 5 | 1 |
| 2 | replaces tails[0] = 5 | 2 | 1 |
| 8 | after the end: the list grows | 2 8 | 2 |
| 6 | replaces tails[1] = 8 | 2 6 | 2 |
| 3 | replaces tails[1] = 6 | 2 3 | 2 |
| 6 | after the end: the list grows | 2 3 6 | 3 |
| 9 | after the end: the list grows | 2 3 6 9 | 4 |
| 7 | replaces tails[3] = 9 | 2 3 6 7 | 4 |

The longest increasing subsequence has 4 numbers. The final list `2 3 6 7` happens to be a real subsequence of this input, but that is luck: it is only a record of the smallest endings. For the input 2 5 3 1 the list ends as `1 3`, and in the input the 1 comes after the 3.
