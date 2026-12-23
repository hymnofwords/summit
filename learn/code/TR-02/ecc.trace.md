The two ends of a longest path are towns 6 and 9. For every town the farthest town is one of them.

| town | distance to 6 | distance to 9 | farthest distance (larger of the two) |
|:---:|:---:|:---:|:---:|
| 1 | 3 | 3 | 3 |
| 2 | 2 | 4 | 4 |
| 3 | 4 | 2 | 4 |
| 4 | 3 | 5 | 5 |
| 5 | 1 | 5 | 5 |
| 6 | 0 | 6 | 6 |
| 7 | 2 | 6 | 6 |
| 8 | 5 | 1 | 5 |
| 9 | 6 | 0 | 6 |

The smallest farthest distance is 3, reached only by town 1: that town is the centre.

How many towns have their farthest town within k roads:

| k | 2 | 3 | 4 | 5 | 6 |
|:---|:---:|:---:|:---:|:---:|:---:|
| towns | 0 | 1 | 3 | 6 | 9 | 

The same numbers by two sweeps over the tree rooted at 1. `down` is the longest path that starts at the town and goes into its subtree; `up` is the longest path that starts by stepping to the parent.

| town | down | up | max(down, up) | agrees with the table above |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 3 | 0 | 3 | yes |
| 2 | 2 | 4 | 4 | yes |
| 3 | 2 | 4 | 4 | yes |
| 4 | 0 | 5 | 5 | yes |
| 5 | 1 | 5 | 5 | yes |
| 8 | 1 | 5 | 5 | yes |
| 6 | 0 | 6 | 6 | yes |
| 7 | 0 | 6 | 6 | yes |
| 9 | 0 | 6 | 6 | yes |

The table shows the second method on the same tree. It needs no second search, and it keeps working when the roads carry values that may be negative, where the two-passes trick fails.
