| You write | C++ reads | Value |
|---|---|---:|
| `a + b * c` | `a + (b * c)` | 30 |
| `(a + b) * c` | the same | 110 |
| `a / b * c` | `(a / b) * c` | 50 |
| `a / (b * c)` | the same | 2 |
| `a - b - c` | `(a - b) - c` | 13 |
| `a % c + b` | `(a % c) + b` | 2 |
| `-a % 3` | `(-a) % 3` | -2 |
