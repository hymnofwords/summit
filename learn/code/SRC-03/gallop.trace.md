| Look | Phase | Index asked | Value | ≥ 50? | Markers afterwards |
|---:|---|---:|---:|---|---|
| 1 | start | 0 | 1 | no | lo = 0 |
| 2 | gallop | 1 | 4 | no | lo = 1, next try 2 |
| 3 | gallop | 2 | 9 | no | lo = 2, next try 4 |
| 4 | gallop | 4 | 25 | no | lo = 4, next try 8 |
| 5 | gallop | 8 | 81 | yes | lo = 4, hi = 8 |
| 6 | template | 6 | 49 | no | lo = 6, hi = 8 |
| 7 | template | 7 | 64 | yes | lo = 6, hi = 7 |

Answer: index 7 (value 64), after 7 looks, in a list of 1000000 values.
