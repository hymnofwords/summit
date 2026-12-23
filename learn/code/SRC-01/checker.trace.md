coins 4, 3, 1

| target | greedy | brute force | agree |
|---:|---:|---:|:---:|
| 1 | 1 | 1 | yes |
| 2 | 2 | 2 | yes |
| 3 | 1 | 1 | yes |
| 4 | 1 | 1 | yes |
| 5 | 2 | 2 | yes |
| 6 | 3 | 2 | NO |
| 7 | 2 | 2 | yes |
| 8 | 2 | 2 | yes |
| 9 | 3 | 3 | yes |
| 10 | 4 | 3 | NO |
| 11 | 3 | 3 | yes |
| 12 | 3 | 3 | yes |

first target where the quick idea fails: 6

with coins 25, 10, 5, 1 greedy and brute force agree for every target from 0 to 60

| n | strings with no two neighbouring 1s |
|---:|---:|
| 1 | 2 |
| 2 | 3 |
| 3 | 5 |
| 4 | 8 |
| 5 | 13 |
| 6 | 21 |
| 7 | 34 |
| 8 | 55 |
| 9 | 89 |
| 10 | 144 |
| 11 | 233 |
| 12 | 377 |
| 13 | 610 |
| 14 | 987 |

each value is the sum of the two before it, checked for n up to 20
