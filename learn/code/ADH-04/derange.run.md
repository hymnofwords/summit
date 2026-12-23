```output
| n | answer | permutations looked at by brute force before reaching it | permutations in total |
|---:|---|---:|---:|
| 2 | 2 1 | 2 | 2 |
| 3 | 2 3 1 | 4 | 6 |
| 4 | 2 1 4 3 | 8 | 24 |
| 5 | 2 1 4 5 3 | 28 | 120 |
| 6 | 2 1 4 3 6 5 | 128 | 720 |
| 7 | 2 1 4 3 6 7 5 | 748 | 5040 |
| 8 | 2 1 4 3 6 5 8 7 | 5168 | 40320 |
| 9 | 2 1 4 3 6 5 8 9 7 | 41068 | 362880 |
| 10 | 2 1 4 3 6 5 8 7 10 9 | 368048 | 3628800 |

The answer always sits close to the front of the list because the smallest numbers go first, but the search still looks at more and more permutations as n grows; the construction writes the answer in n steps.
```

Exit code: 0
