| Round | lo | hi | mid = (lo + hi) / 2 | a[mid] | a[mid] ≤ 6? | Move |
|---:|---:|---:|---:|---:|---|---|
| 1 | 0 | 3 | 1 | 3 | yes | lo = mid = 1 |
| 2 | 1 | 3 | 2 | 5 | yes | lo = mid = 2 |
| 3 | 2 | 3 | 2 | 5 | yes | lo = mid = 2 |
| 4 | 2 | 3 | 2 | 5 | yes | lo = mid = 2 |
| 5 | 2 | 3 | 2 | 5 | yes | lo = mid = 2 |
| 6 | 2 | 3 | 2 | 5 | yes | lo = mid = 2 |

After 6 rounds lo = 2 and hi = 3. Nothing has changed since round 3, and nothing ever will.
