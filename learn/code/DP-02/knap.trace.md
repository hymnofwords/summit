Capacity runs downwards (each item used at most once):

| after item | best[0] | best[1] | best[2] | best[3] | best[4] | best[5] | best[6] | best[7] |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| start | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| item 1 (weight 3, value 4) | 0 | 0 | 0 | 4 | 4 | 4 | 4 | 4 |
| item 2 (weight 4, value 5) | 0 | 0 | 0 | 4 | 5 | 5 | 5 | 9 |
| item 3 (weight 5, value 6) | 0 | 0 | 0 | 4 | 5 | 6 | 6 | 9 |

Answer for capacity 7: 9.

Capacity runs upwards (the same item can be used again):

| after item | best[0] | best[1] | best[2] | best[3] | best[4] | best[5] | best[6] | best[7] |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| start | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| item 1 (weight 3, value 4) | 0 | 0 | 0 | 4 | 4 | 4 | 8 | 8 |
| item 2 (weight 4, value 5) | 0 | 0 | 0 | 4 | 5 | 5 | 8 | 9 |
| item 3 (weight 5, value 6) | 0 | 0 | 0 | 4 | 5 | 6 | 8 | 9 |

Answer for capacity 7: 9.

The two rows differ after item 1: going upwards fills best[6] with 8, because the weight-3 item was used twice. The right answer for one copy of each item is 9 (items 1 and 2).
