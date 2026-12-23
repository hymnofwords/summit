limit 20; moves: x to 2x, x to x + 3 (only while the result is at most 20)

| step | number taken | its neighbours (computed now) | new ones | found so far |
|---:|---:|:---|:---|---:|
| 1 | 1 | 2, 4 | 2, 4 | 3 |
| 2 | 2 | 4, 5 | 5 | 4 |
| 3 | 4 | 8, 7 | 8, 7 | 6 |
| 4 | 5 | 10, 8 | 10 | 7 |
| 5 | 8 | 16, 11 | 16, 11 | 9 |
| 6 | 7 | 14, 10 | 14 | 10 |
| 7 | 10 | 20, 13 | 20, 13 | 12 |
| 8 | 16 | 19 | 19 | 13 |
| 9 | 11 | 14 | none | 13 |
| 10 | 14 | 17 | 17 | 14 |
| 11 | 20 | none | none | 14 |
| 12 | 13 | 16 | none | 14 |
| 13 | 19 | none | none | 14 |
| 14 | 17 | 20 | none | 14 |

Reached 14 numbers: 1 2 4 5 7 8 10 11 13 14 16 17 19 20 
