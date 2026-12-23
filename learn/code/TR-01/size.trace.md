edges: 1-2, 1-3, 1-4, 2-5, 2-6, 4-7, 7-8

Pass 1, visiting order: 1 4 7 8 3 2 6 5 
depths in node order 1..8: 0 1 1 1 2 2 2 3 

Pass 2, from the back of the order:

| node taken | adds its size to | sizes of 1..8 afterwards |
|---:|:---|:---|
| 5 | parent 2 | 1 2 1 1 1 1 1 1 |
| 6 | parent 2 | 1 3 1 1 1 1 1 1 |
| 2 | parent 1 | 4 3 1 1 1 1 1 1 |
| 3 | parent 1 | 5 3 1 1 1 1 1 1 |
| 8 | parent 7 | 5 3 1 1 1 1 2 1 |
| 7 | parent 4 | 5 3 1 3 1 1 2 1 |
| 4 | parent 1 | 8 3 1 3 1 1 2 1 |

Sum of sizes = 20. Sum of (depth + 1) = 20. Each node is counted once for every ancestor it has, itself included.
