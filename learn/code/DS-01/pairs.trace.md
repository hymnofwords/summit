| value | count c | pairs c(c-1)/2 |
|---:|---:|---:|
| 1 | 1 | 0 |
| 4 | 3 | 3 |
| 7 | 2 | 1 |
| 9 | 1 | 0 |

Equal pairs: 4 (online: 4). Equal triples: 1. Pairs of different values: 17.

| i | a[i] | a[i] - i |
|---:|---:|---:|
| 0 | 5 | 5 |
| 1 | 6 | 5 |
| 2 | 2 | 0 |
| 3 | 8 | 5 |
| 4 | 4 | 0 |
| 5 | 9 | 4 |

Pairs with a[j] - a[i] = j - i: 4.

| number | remainder mod 5 |
|---:|---:|
| -7 | 3 |
| 3 | 3 |
| 14 | 4 |
| 8 | 3 |
| -1 | 4 |
| 5 | 0 |

Pairs whose difference is a multiple of 5: 4.

All counts matched a loop over every pair (and triple) on 800 random lists.

With n = 200000 equal items there are 19999900000 pairs, far above the int limit of 2147483647 (an int would hold -1474936480).
