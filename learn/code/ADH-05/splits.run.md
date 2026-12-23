```output
| split rule (the question cuts off this part of the candidates) | n = 1000 | n = 1000000 | n = 10^9 |
|---|---:|---:|---:|
| 50% cut off, 50% left | 10 | 20 | 30 |
| 45% cut off, 55% left | 12 | 24 | 36 |
| 40% cut off, 60% left | 14 | 28 | 41 |
| 25% cut off, 75% left | 24 | 48 | 72 |
| 10% cut off, 90% left | 58 | 123 | 189 |
| 1% cut off, 99% left | 380 | 1072 | 1760 |
| one place at a time (a linear scan) | 999 | 999999 | 999999999 |

The even split is the best a yes-or-no question can do. A split that is only a little uneven already costs several extra questions, and a very uneven one is no better than scanning.
```

Exit code: 0
