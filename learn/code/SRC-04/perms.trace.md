Permutations of 1 2 3 by the used-array search, then by swapping:

| used-array (dictionary order) | swap method |
|---|---|
| 123 | 123 |
| 132 | 132 |
| 213 | 213 |
| 231 | 231 |
| 312 | 321 |
| 321 | 312 |

Counts, with the number of calls the rules need:

| n | n! | no fixed point | calls | displacement at most n | calls |
|---:|---:|---:|---:|---:|---:|
| 1 | 1 | 0 | 1 | 1 | 2 |
| 2 | 2 | 1 | 3 | 2 | 5 |
| 3 | 6 | 2 | 8 | 3 | 13 |
| 4 | 24 | 9 | 31 | 11 | 45 |
| 5 | 120 | 44 | 147 | 17 | 126 |
| 6 | 720 | 265 | 853 | 70 | 442 |
| 7 | 5040 | 1854 | 5824 | 108 | 1222 |
| 8 | 40320 | 14833 | 45741 | 483 | 4080 |

Both rules matched a full scan of all permutations for every n from 1 to 8.
