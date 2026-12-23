Requirements in the order announced: 1-2, 1-3, 2-4, 3-4, 3-5, 4-6, 5-6, 6-3, 6-7, 5-7. The eighth one, 6 before 3, closes the cycle 3, 4, 6, 3.

| step | task taken | counters of the tasks not yet taken |
|:---:|:---:|:---|
| 0 | none | 1:0  2:1  3:2  4:2  5:1  6:2  7:2 |
| 1 | 1 | 2:0  3:1  4:2  5:1  6:2  7:2 |
| 2 | 2 | 3:1  4:1  5:1  6:2  7:2 |

The queue is empty after 2 tasks, but 5 tasks were never taken: 3, 4, 5, 6, 7. Each of them still waits for something. Tasks 3, 4 and 6 wait for each other in a circle; tasks 5 and 7 wait for tasks of that circle.

A depth-first search with three colours finds an actual cycle. Colour 1 means on the current path, colour 2 means finished.

| step | event | path |
|:---:|:---|:---|
| 1 | enter 1 | 1 |
| 2 | enter 2 | 1, 2 |
| 3 | enter 4 | 1, 2, 4 |
| 4 | enter 6 | 1, 2, 4, 6 |
| 5 | enter 3 | 1, 2, 4, 6, 3 |
| 6 | from 3 the edge to 4 meets a colour 1 task | 1, 2, 4, 6, 3 |

The path from 4 to the end closes the cycle: 4, 6, 3, 4.
