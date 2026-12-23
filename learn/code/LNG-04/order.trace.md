| Expression | First step | Result |
|---|---|---:|
| `done / total * 100` | 45 / 60 = 0 | 0 |
| `done * 100 / total` | 45 · 100 = 4500 | 75 |
| `100.0 * done / total` | 100.0 · 45 = 4500, a decimal | 75 |
| `double(done) / total * 100` | 45.0 / 60 = 0.75 | 75 |
| `double(done / total) * 100` | 45 / 60 = 0, converted too late | 0 |
