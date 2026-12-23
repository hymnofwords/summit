| Node | Covers | k here | Free seats in the left half | Decision | k for the next step |
|---:|---|---:|---:|---|---:|
| 1 | [0, 7] | 4 | 3 | 3 < 4: skip the left half, go right to node 3 | 4 − 3 = 1 |
| 3 | [4, 7] | 1 | 1 | 1 ≥ 1: go left to node 6 | 1 |
| 6 | [4, 5] | 1 | 0 | 0 < 1: skip the left half, go right to node 13 | 1 − 0 = 1 |
| 13 | [5, 5] | 1 | | a leaf: the answer is index 5 | |

kth(4) = 5. Check: the free seats are at 0, 2, 3, 5, 7, and the 4th of them is 5.
