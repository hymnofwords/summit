```output
C++ gives -7 % 3 = -1 and 7 % 3 = 1, although both leave the same distance to a multiple of 3 on a clock.

| numbers allowed | random cases | wrong with the plain `%` | wrong with the fixed remainder |
|---|---:|---:|---:|
| from 0 to 9 | 20000 | 0 | 0 |
| from -1 to 9 | 20000 | 436 | 0 |
| from -9 to 9 | 20000 | 1723 | 0 |
```

Exit code: 0
