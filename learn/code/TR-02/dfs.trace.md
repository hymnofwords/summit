An explicit stack with one pointer per town (`next`). The top of the stack is the town the recursive version would be inside.

| step | stack (bottom to top) | what happens |
|:---:|:---|:---|
| 0 | 1 | start at the root |
| 1 | 1 2 | go down from 1 to 2 (push) |
| 2 | 1 2 | neighbour 1 of 2 is the parent: skip |
| 3 | 1 2 4 | go down from 2 to 4 (push) |
| 4 | 1 2 4 | neighbour 2 of 4 is the parent: skip |
| 5 | 1 2 | all neighbours of 4 done: finish 4 (pop) |
| 6 | 1 2 5 | go down from 2 to 5 (push) |
| 7 | 1 2 5 | neighbour 2 of 5 is the parent: skip |
| 8 | 1 2 5 6 | go down from 5 to 6 (push) |
| 9 | 1 2 5 6 | neighbour 5 of 6 is the parent: skip |
| 10 | 1 2 5 | all neighbours of 6 done: finish 6 (pop) |
| 11 | 1 2 5 7 | go down from 5 to 7 (push) |
| 12 | 1 2 5 7 | neighbour 5 of 7 is the parent: skip |
| 13 | 1 2 5 | all neighbours of 7 done: finish 7 (pop) |
| 14 | 1 2 | all neighbours of 5 done: finish 5 (pop) |
| 15 | 1 | all neighbours of 2 done: finish 2 (pop) |
| 16 | 1 3 | go down from 1 to 3 (push) |
| 17 | 1 3 | neighbour 1 of 3 is the parent: skip |
| 18 | 1 3 8 | go down from 3 to 8 (push) |
| 19 | 1 3 8 | neighbour 3 of 8 is the parent: skip |
| 20 | 1 3 8 9 | go down from 8 to 9 (push) |
| 21 | 1 3 8 9 | neighbour 8 of 9 is the parent: skip |
| 22 | 1 3 8 | all neighbours of 9 done: finish 9 (pop) |
| 23 | 1 3 | all neighbours of 8 done: finish 8 (pop) |
| 24 | 1 | all neighbours of 3 done: finish 3 (pop) |
| 25 | (empty) | all neighbours of 1 done: finish 1 (pop) |

The towns finish in the order 4, 6, 7, 5, 2, 9, 8, 3, 1. Every town finishes after everything below it: this is the order that bottom-up sums need.

The shorter way to the same kind of order. Listing the towns by a queue gives an order in which every parent comes before its children: 1, 2, 3, 4, 5, 8, 6, 7, 9. Read it backwards and every town comes before its parent: 9, 7, 6, 8, 5, 4, 3, 2, 1. Subtree sums are then one backwards loop.
