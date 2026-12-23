```output
| n | mt19937 tickets | rand() tickets | tickets 1, 2, 3, ... |
|---:|---:|---:|---:|
| 1000 | 20 | 23 | 1000 |
| 4000 | 24 | 27 | 4000 |
| 16000 | 35 | 33 | 16000 |

RAND_MAX is 32767 here. One million sorted keys with mt19937 tickets give height 47.
```

Exit code: 0
