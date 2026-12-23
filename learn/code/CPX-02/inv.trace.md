Merging the sorted halves 2 4 5 and 1 3 6, counting inversions across them.

| step | taken | from | left elements still waiting | inversions added | total |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 1 | right | 3 | 3 | 3 |
| 2 | 2 | left | 2 | 0 | 3 |
| 3 | 3 | right | 2 | 2 | 5 |
| 4 | 4 | left | 1 | 0 | 5 |
| 5 | 5 | left | 0 | 0 | 5 |
| 6 | 6 | right | 0 | 0 | 5 |

5 pairs cross the middle: (2,1), (4,1), (5,1), (4,3), (5,3).
