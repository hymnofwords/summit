| value | via +1 | via x2 | via x3 | steps | best last operation |
|---:|---:|---:|---:|---:|:---|
| 1 | - | - | - | 0 | start |
| 2 | 1 | 1 | - | 1 | +1 from 1 |
| 3 | 2 | - | 1 | 1 | x3 from 1 |
| 4 | 2 | 2 | - | 2 | +1 from 3 |
| 5 | 3 | - | - | 3 | +1 from 4 |
| 6 | 4 | 2 | 2 | 2 | x2 from 3 |
| 7 | 3 | - | - | 3 | +1 from 6 |
| 8 | 4 | 3 | - | 3 | x2 from 4 |
| 9 | 4 | - | 2 | 2 | x3 from 3 |
| 10 | 3 | 4 | - | 3 | +1 from 9 |
| 11 | 4 | - | - | 4 | +1 from 10 |
| 12 | 5 | 3 | 3 | 3 | x2 from 6 |
| 13 | 4 | - | - | 4 | +1 from 12 |

Walking back from 13: 13 <- 12 <- 6 <- 3 <- 1, which is 4 operations.
