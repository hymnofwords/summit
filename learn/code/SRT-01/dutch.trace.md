| step | low | mid | high | a[mid] | row |
|---:|---:|---:|---:|---:|---|
| 1 | 0 | 0 | 8 | 2 | 2 0 1 2 1 0 0 2 1 |
| 2 | 0 | 0 | 7 | 1 | 1 0 1 2 1 0 0 2 2 |
| 3 | 0 | 1 | 7 | 0 | 1 0 1 2 1 0 0 2 2 |
| 4 | 1 | 2 | 7 | 1 | 0 1 1 2 1 0 0 2 2 |
| 5 | 1 | 3 | 7 | 2 | 0 1 1 2 1 0 0 2 2 |
| 6 | 1 | 3 | 6 | 2 | 0 1 1 2 1 0 0 2 2 |
| 7 | 1 | 3 | 5 | 0 | 0 1 1 0 1 0 2 2 2 |
| 8 | 2 | 4 | 5 | 1 | 0 0 1 1 1 0 2 2 2 |
| 9 | 2 | 5 | 5 | 0 | 0 0 1 1 1 0 2 2 2 |

final row: 0 0 0 1 1 1 2 2 2

evens first, order kept: 2 8 6 4 5 3 1 7 (4 evens)

| n = 4000 | two-way quick sort, comparisons | three-way quick sort, comparisons |
|---|---:|---:|
| all values equal | 7998000 | 4000 |
| 3 different values | 2674398 | 7895 |
| all values different | 56602 | 52952 |
