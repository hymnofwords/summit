Merging 1 4 4 9 12 with 2 4 7 12 15 20:

| step | i | j | a[i] | b[j] | taken |
|---:|---:|---:|---:|---:|---|
| 1 | 0 | 0 | 1 | 2 | 1 from a |
| 2 | 1 | 0 | 4 | 2 | 2 from b |
| 3 | 1 | 1 | 4 | 4 | 4 from a |
| 4 | 2 | 1 | 4 | 4 | 4 from a |
| 5 | 3 | 1 | 9 | 4 | 4 from b |
| 6 | 3 | 2 | 9 | 7 | 7 from b |
| 7 | 3 | 3 | 9 | 12 | 9 from a |
| 8 | 4 | 3 | 12 | 12 | 12 from a |

One list ran out (a has 0 left, b has 3 left): copy the rest.

Merged: 1 2 4 4 4 7 9 12 12 15 20 

| set | values |
|---|---|
| in both | 4 12 |
| in either | 1 2 4 7 9 12 15 20 |
| only in the first | 1 9 |

| b[j] | smaller values in a | running total |
|---:|---:|---:|
| 2 | 1 | 1 |
| 4 | 1 | 2 |
| 7 | 3 | 5 |
| 12 | 4 | 9 |
| 15 | 5 | 14 |
| 20 | 5 | 19 |

Pairs with a[i] < b[j]: 19.

Closest values across 10 31 50 and 20 27 70: gap 4.

All four routines matched the standard library and double loops on 3000 random pairs of lists.
