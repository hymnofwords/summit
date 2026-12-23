| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| a[i] | 12 | 7 | 18 | 5 | 20 | 3 | 15 | 8 | 6 | 14 | – |
| even? | 1 | 0 | 1 | 0 | 1 | 0 | 0 | 1 | 1 | 1 | – |
| C[i] | 0 | 1 | 1 | 2 | 2 | 3 | 3 | 3 | 4 | 5 | 6 |

| letter | range | by loop | by table |
|---|---|---:|---:|
| a | [0, 11) | 5 | 5 - 0 = 5 |
| b | [3, 22) | 3 | 4 - 1 = 3 |
| r | [5, 9) | 0 | 1 - 1 = 0 |
| z | [0, 22) | 0 | 0 - 0 = 0 |
| a | [10, 10) | 0 | 4 - 4 = 0 |

| range | all equal | check by loop |
|---|:---:|:---:|
| [0, 3) | yes | yes |
| [0, 4) | no | no |
| [3, 5) | yes | yes |
| [5, 9) | yes | yes |
| [5, 10) | no | no |
| [6, 7) | yes | yes |

| move | balance |
|---:|---:|
| 5 | 5 |
| -3 | 2 |
| -4 | -2 |
| 2 | 0 |
| -1 | -1 |
| 6 | 5 |
| -8 | -3 |
| 2 | -1 |

Lowest balance -3, first below zero after move 3; balance is exactly zero after 1 move(s).

| target | first number of days whose total reaches it |
|---:|---:|
| 0 | 0 |
| 3 | 1 |
| 8 | 4 |
| 15 | 6 |
| 30 | 8 |
| 31 | never |
| 100 | never |

The letter table matched a loop on 9000 random queries.
