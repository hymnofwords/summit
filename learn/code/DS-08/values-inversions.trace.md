| Step j | a[j] | Board before (boxes 0 1 2 3 4) | Earlier and bigger: boxes a[j] + 1 to 4 | Running total |
|---:|---:|---|---:|---:|
| 0 | 3 | 0 0 0 0 0 | 0 | 0 |
| 1 | 1 | 0 0 0 1 0 | 1 | 1 |
| 2 | 4 | 0 1 0 1 0 | 0 | 1 |
| 3 | 0 | 0 1 0 1 1 | 3 | 4 |
| 4 | 2 | 1 1 0 1 1 | 2 | 6 |
| 5 | 1 | 1 1 1 1 1 | 3 | 9 |

Inversions: 9. Check by listing every pair with the bigger value first: (3, 1), (3, 0), (3, 2), (3, 1), (1, 0), (4, 0), (4, 2), (4, 1), (2, 1), which is 9 pairs.
