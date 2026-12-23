Moving a warehouse along a road. Total distance from town 1 is the sum of the depths. Stepping from a parent p to its child v makes the size(v) towns below v one road nearer and the other n - size(v) towns one road further, so total(v) = total(p) + n - 2 * size(v).

| town | size of subtree | depth | step: n - 2 * size | total distance to all towns |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 9 | 0 | (root) | 17 |
| 2 | 5 | 1 | -1 | 16 |
| 3 | 3 | 1 | 3 | 20 |
| 4 | 1 | 2 | 7 | 23 |
| 5 | 3 | 2 | 3 | 19 |
| 8 | 2 | 2 | 5 | 25 |
| 6 | 1 | 3 | 7 | 26 |
| 7 | 1 | 3 | 7 | 26 |
| 9 | 1 | 3 | 7 | 32 |

The smallest total is 16, at town 2. A town with more than half of all towns below it (size above 4.5) is a better place than its parent.

Best connected group of exactly k = 3 towns with values 1:5, 2:-4, 3:3, 4:6, 5:-2, 6:5, 7:3, 8:-4, 9:6. `group[v][j]` = best total of a connected group of j towns inside the subtree of v that contains v; '-' means impossible.

| town | size | group[v][1] | group[v][2] | group[v][3] | table length |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 9 | 1 | 6 | - | - | 2 |
| 7 | 1 | 3 | - | - | 2 |
| 6 | 1 | 5 | - | - | 2 |
| 8 | 2 | -4 | 2 | - | 3 |
| 5 | 3 | -2 | 3 | 6 | 4 |
| 4 | 1 | 6 | - | - | 2 |
| 3 | 3 | 3 | -1 | 5 | 4 |
| 2 | 5 | -4 | 2 | 0 | 4 |
| 1 | 9 | 5 | 8 | 7 | 4 |

The best group of 3 has total 7: towns 1, 2 and 4, worth 5 - 4 + 6. It is the largest entry of the last column. The merge loops ran 15 times in all; a table never grows beyond k + 1 = 4 entries, so the work stays near n * k.
