Array 2 0 0 3 0 (0 = free), values 1 to 4, neighbours differ by at most 1. `ways[v]` = number of fillings of the prefix whose last value is v.

| position | known value | ways[1] | ways[2] | ways[3] | ways[4] | total |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 2 | 0 | 1 | 0 | 0 | 1 |
| 2 | free | 1 | 1 | 1 | 0 | 3 |
| 3 | free | 2 | 3 | 2 | 1 | 8 |
| 4 | 3 | 0 | 0 | 6 | 0 | 6 |
| 5 | free | 0 | 6 | 6 | 6 | 18 |
