Durations of tasks 1 to 7: 2, 3, 1, 4, 2, 1, 2 days. A task starts when its last requirement is finished.

| task | days | earliest start | earliest finish | latest finish | latest start | slack | critical |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 2 | 0 | 2 | 2 | 0 | 0 | yes |
| 2 | 3 | 2 | 5 | 5 | 2 | 0 | yes |
| 3 | 1 | 2 | 3 | 5 | 4 | 2 | no |
| 4 | 4 | 5 | 9 | 9 | 5 | 0 | yes |
| 5 | 2 | 3 | 5 | 9 | 7 | 4 | no |
| 6 | 1 | 9 | 10 | 10 | 9 | 0 | yes |
| 7 | 2 | 10 | 12 | 12 | 10 | 0 | yes |

The project takes 12 days, and 5 tasks (1, 2, 4, 6, 7) have no slack. Tasks 3 and 5 can slip by 2 and 4 days without moving the end.

Counting routes from task 1 along the requirement arrows, in the same order:

| take | routes into each task after the step | 
|:---:|:---|
| 1 | 1:1  2:1  3:1  4:0  5:0  6:0  7:0 |
| 2 | 1:1  2:1  3:1  4:1  5:0  6:0  7:0 |
| 3 | 1:1  2:1  3:1  4:2  5:1  6:0  7:0 |
| 4 | 1:1  2:1  3:1  4:2  5:1  6:2  7:0 |
| 5 | 1:1  2:1  3:1  4:2  5:1  6:3  7:1 |
| 6 | 1:1  2:1  3:1  4:2  5:1  6:3  7:4 |
| 7 | 1:1  2:1  3:1  4:2  5:1  6:3  7:4 |

There are 4 routes from task 1 to task 7. A task is finished (its count is final) at the moment it is taken, because every arrow into it comes from a task that was taken earlier.
