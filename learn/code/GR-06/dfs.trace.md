Depth-first search from task 1, trying the tasks after each task in the order they were written. A task is finished when every task after it is finished.

| clock | event | path (stack) after the event | finished list so far |
|:---:|:---|:---|:---|
| 1 | enter 1 | 1 | (empty) |
| 2 | enter 2 | 1, 2 | (empty) |
| 3 | enter 4 | 1, 2, 4 | (empty) |
| 4 | enter 6 | 1, 2, 4, 6 | (empty) |
| 5 | enter 7 | 1, 2, 4, 6, 7 | (empty) |
| 6 | finish 7 | 1, 2, 4, 6 | 7 |
| 7 | finish 6 | 1, 2, 4 | 7, 6 |
| 8 | finish 4 | 1, 2 | 7, 6, 4 |
| 9 | finish 2 | 1 | 7, 6, 4, 2 |
| 10 | enter 3 | 1, 3 | 7, 6, 4, 2 |
| 11 | enter 5 | 1, 3, 5 | 7, 6, 4, 2 |
| 12 | finish 5 | 1, 3 | 7, 6, 4, 2, 5 |
| 13 | finish 3 | 1 | 7, 6, 4, 2, 5, 3 |
| 14 | finish 1 | (empty) | 7, 6, 4, 2, 5, 3, 1 |

Finishing order: 7, 6, 4, 2, 5, 3, 1. Read backwards it gives the order 1, 3, 5, 2, 4, 6, 7.

| requirement a before b | position of a | position of b | respected |
|:---:|:---:|:---:|:---:|
| 1 before 2 | 1 | 4 | yes |
| 1 before 3 | 1 | 2 | yes |
| 2 before 4 | 4 | 5 | yes |
| 3 before 4 | 2 | 5 | yes |
| 3 before 5 | 2 | 3 | yes |
| 4 before 6 | 5 | 6 | yes |
| 5 before 6 | 3 | 6 | yes |
| 6 before 7 | 6 | 7 | yes |
| 5 before 7 | 3 | 7 | yes |

Every requirement goes from an earlier position to a later one. The reason is that a task always finishes after every task that comes after it, so in the finishing list it stands to the right of them.
