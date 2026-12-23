Next strictly greater value to the right (position n = 8 means none):

| position | value | next greater at | its value |
|---:|---:|---:|---:|
| 0 | 3 | 2 | 4 |
| 1 | 1 | 2 | 4 |
| 2 | 4 | 4 | 5 |
| 3 | 1 | 4 | 5 |
| 4 | 5 | 5 | 9 |
| 5 | 9 | 8 | - |
| 6 | 2 | 7 | 6 |
| 7 | 6 | 8 | - |

Price spans for prices 100 80 60 70 60 75 85: 1 1 1 2 1 4 6 

Largest rectangle under bars 2 1 5 6 2 3: 10 (the bars 5 and 6, width 2, height 5, give 10)

The stack versions matched the slow definitions on 6000 random arrays, and the number of pops never passed n (largest seen: 99999 pops for 100000 items).
