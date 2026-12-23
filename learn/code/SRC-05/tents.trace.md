| step | lo (works) | hi (fails) | mid = gap tried | tents the greedy walk places | enough (3)? | what changes |
|---:|---:|---:|---:|---|:---:|---|
| 1 | 0 | 6 | 3 | 1, 4, 8, 12 (4) | yes | lo = 3 |
| 2 | 3 | 6 | 4 | 1, 8, 12 (3) | yes | lo = 4 |
| 3 | 4 | 6 | 5 | 1, 8 (2) | no | hi = 5 |

The markers are neighbours (lo = 4, hi = 5): the largest gap that works is 4.
