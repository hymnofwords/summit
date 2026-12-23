| a | b | `a == b` | `abs(a - b) < 1e-9` | `same(a, b)` |
|---|---|---|---|---|
| 0.1 + 0.2 | 0.3 | no | yes | yes |
| 1000.1 added a million times | 1,000,100,000 | no | no | yes |
| 2.0 | 2.001 | no | no | no |
| 10^−12 | 2·10^−12 | no | yes | yes |
