counter starts at 10. byValue = `[counter]() mutable { return ++counter; }`, byRef = `[&counter]() { return ++counter; }`

| step | call | returns | counter outside afterwards |
|---:|---|---:|---:|
| 1 | `byValue()` | 11 | 10 |
| 2 | `byValue()` | 12 | 10 |
| 3 | `byRef()` | 11 | 11 |
| 4 | `byValue()` | 13 | 11 |
| 5 | `byRef()` | 12 | 12 |
