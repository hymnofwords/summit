```output
| queries | cells read by adding them up | table lookups with `pre` | answers agree |
|---:|---:|---:|---|
| 10 | 1277967 | 40 | yes |
| 100 | 12490366 | 400 | yes |
| 1000 | 104098093 | 4000 | yes |

Building `pre` once reads each of the 1000000 cells once.
```

Exit code: 0
