Requirements (a before b): 1-2, 1-3, 2-4, 3-4, 3-5, 4-6, 5-6, 6-7, 5-7. The counter of a task is the number of requirements still unmet. The queue holds the tasks whose counter is 0.

| step | task taken | counters after the step (tasks not yet queued) | queue after the step | order so far |
|:---:|:---:|:---|:---|:---|
| 0 | none yet | 2:1  3:1  4:2  5:1  6:2  7:2 | 1 | (empty) |
| 1 | 1 | 4:2  5:1  6:2  7:2 | 2, 3 | 1 |
| 2 | 2 | 4:1  5:1  6:2  7:2 | 3 | 1, 2 |
| 3 | 3 | 6:2  7:2 | 4, 5 | 1, 2, 3 |
| 4 | 4 | 6:1  7:2 | 5 | 1, 2, 3, 4 |
| 5 | 5 | 7:1 | 6 | 1, 2, 3, 4, 5 |
| 6 | 6 | (none) | 7 | 1, 2, 3, 4, 5, 6 |
| 7 | 7 | (none) | (empty) | 1, 2, 3, 4, 5, 6, 7 |

All 7 tasks were taken, so the requirements have no cycle. Task 6 became ready only at step 5, when both 4 and 5 had been taken; task 7 became ready right after 6.

The same run in rounds. Each round takes every task that is ready at its start:

| round | tasks in the round | released for the next round |
|:---:|:---|:---|
| 1 | 1 | 2, 3 |
| 2 | 2, 3 | 4, 5 |
| 3 | 4, 5 | 6 |
| 4 | 6 | 7 |
| 5 | 7 | (empty) |

There are 5 rounds, and the widest round holds 2 tasks. The number of rounds is the number of tasks on the longest chain of requirements.
