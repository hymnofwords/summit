| loop header | copies made over 4 elements |
|---|---:|
| `for (auto p : v)` | 4 |
| `for (auto& p : v)` | 0 |
| `for (const auto& p : v)` | 0 |
| `for (auto kv : m)   // map of Probe` | 4 |
| `for (const auto& kv : m)` | 0 |
| `for (const auto& [k, p] : m)` | 0 |
