| Expression | Type of the multiplication | Result |
|---|---|---:|
| `rows * seats` | `int` | -1794967296 |
| `(long long)(rows * seats)` | `int`, converted too late | -1794967296 |
| `(long long)rows * seats` | `long long` | 2500000000 |
| `1LL * rows * seats` | `long long` | 2500000000 |
| `rows * seats * 1LL` | `int` first, then `long long` | -1794967296 |
