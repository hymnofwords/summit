Road 0 to 10. Intervals sorted by left end: [0,3] [1,4] [2,5] [4,8] [6,7] [7,10] 

| round | covered so far | intervals starting at or before it | farthest end | pick | covered after |
|---:|---:|---|---:|---|---:|
| 1 | nothing yet (need point 0) | [0,3]  | 3 | [0,3] | up to 3 |
| 2 | up to 3 | [1,4] [2,5]  | 5 | [2,5] | up to 5 |
| 3 | up to 5 | [4,8]  | 8 | [4,8] | up to 8 |
| 4 | up to 8 | [6,7] [7,10]  | 10 | [7,10] | up to 10 |

The road is covered with 4 intervals.
