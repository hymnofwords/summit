| i | a[i] | best stretch ending at i | best so far |
|---:|---:|---:|---:|
| 0 | 2 | 2 | 2 |
| 1 | -4 | -2 | 2 |
| 2 | 3 | 3 | 3 |
| 3 | 5 | 8 | 8 |
| 4 | -1 | 7 | 8 |
| 5 | 4 | 11 | 11 |
| 6 | -7 | 4 | 11 |
| 7 | 1 | 5 | 11 |

Best stretch: positions 2 to 5 with sum 11.

The scan, the prefix view and the one-removal version matched slow loops on 2000 random arrays.

| array | best stretch | best with one deletion |
|---|---:|---:|
| 2 -4 3 5 -1 4 -7 1 | 11 | 13 |
| 3 -9 4 1 -2 6 -8 5 | 9 | 14 |
| 5 -100 5 | 5 | 10 |
| -3 -1 -2 | -1 | -1 |
| 7 | 7 | 7 |

For 200000 values of 10^9 the best stretch is 200000000000000, so the sums need long long.
