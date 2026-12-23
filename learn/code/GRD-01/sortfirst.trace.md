values 41 8 19 8 30 52, sorted: 8 8 19 30 41 52

| neighbours | difference | equal? |
|---|---:|:---:|
| 8, 8 | 0 | yes |
| 8, 19 | 11 | no |
| 19, 30 | 11 | no |
| 30, 41 | 11 | no |
| 41, 52 | 11 | no |

both checks agree with the all-pairs version on 500 random arrays

time ranges (start, end): (9,12) (1,4) (3,6) (11,15) (20,22) (5,5)

| after sorting by start | block so far |
|---|---|
| (1,4) | [1,4] |
| (3,6) | [1,6] |
| (5,5) | [1,6] |
| (9,12) | [1,6] [9,12] |
| (11,15) | [1,6] [9,15] |
| (20,22) | [1,6] [9,15] [20,22] |

merged ranges: 3

| n | pairs checked without sorting | neighbours checked after sorting |
|---:|---:|---:|
| 1000 | 499500 | 999 |
| 100000 | 4999950000 | 99999 |
| 1000000 | 499999500000 | 999999 |
