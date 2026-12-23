```output
| loop shape | right | wrong answer | stuck |
|---|---:|---:|---:|
| A  two markers on a no and a yes: while (hi - lo > 1), mid = lo + (hi - lo) / 2 | 20000 | 0 | 0 |
| B  while (lo < hi), mid = (lo + hi) / 2, yes: hi = mid, no: lo = mid + 1 | 20000 | 0 | 0 |
| C  while (lo <= hi), yes: hi = mid - 1, no: lo = mid + 1, answer lo | 20000 | 0 | 0 |
| D  while (lo < hi), mid = (lo + hi) / 2, yes: hi = mid, no: lo = mid | 1655 | 0 | 18345 |
| E  while (lo <= hi), yes: hi = mid - 1, no: lo = mid + 1, answer hi | 0 | 20000 | 0 |
| F  while (lo < hi), mid = (lo + hi + 1) / 2, yes: hi = mid, no: lo = mid + 1 | 6572 | 0 | 13428 |
```

Exit code: 0
