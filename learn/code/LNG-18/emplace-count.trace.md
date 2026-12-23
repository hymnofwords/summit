| call | built from (a, b) | copied | moved |
|---|---:|---:|---:|
| `v.push_back(Probe(1, 2))` | 1 | 0 | 1 |
| `v.emplace_back(1, 2)` | 1 | 0 | 0 |
| `v.push_back(p)  with p an existing Probe` | 0 | 1 | 0 |
| `v.push_back(std::move(p))` | 0 | 0 | 1 |
| `three emplace_back, no reserve` | 3 | 0 | 3 |
| `m.emplace(1, Probe(1, 2))` | 1 | 0 | 1 |
| `m.try_emplace(1, 1, 2)` | 1 | 0 | 0 |
| `m.try_emplace(1, 3, 4)  key already there` | 0 | 0 | 0 |
| `m.emplace(1, Probe(3, 4))  key already there` | 1 | 0 | 0 |
