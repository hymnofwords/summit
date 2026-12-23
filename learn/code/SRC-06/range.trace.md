| r | a[r] | max-deque (values) | min-deque (values) | window | range | action |
|---:|---:|---|---|---|---:|---|
| 0 | 4 | 4 | 4 | [4] | 0 | keep |
| 1 | 2 | 4 2 | 2 | [4 2] | 2 | keep |
| 2 | 5 | 5 | 2 5 | [4 2 5] | 3 | keep |
| 3 | 3 | 5 3 | 2 3 | [4 2 5 3] | 3 | keep |
| 4 | 8 | 8 | 8 | [8] | 0 | too wide, l moves |
| 5 | 6 | 8 6 | 6 | [8 6] | 2 | keep |
| 6 | 7 | 8 7 | 6 7 | [8 6 7] | 2 | keep |

The longest calm stretch has length 4.
