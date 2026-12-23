| step | lo | hi | mid = spread limit | groups the greedy walk forms | count | at most 3? | what changes |
|---:|---:|---:|---:|---|---:|:---:|---|
| 1 | -1 | 9 | 4 | [4] [9 5] [12 11] [3] [8] | 5 | no | lo = 4 |
| 2 | 4 | 9 | 6 | [4 9 5] [12 11] [3 8] | 3 | yes | hi = 6 |
| 3 | 4 | 6 | 5 | [4 9 5] [12 11] [3 8] | 3 | yes | hi = 5 |

The markers are neighbours (lo = 4, hi = 5): the answer is 5.
