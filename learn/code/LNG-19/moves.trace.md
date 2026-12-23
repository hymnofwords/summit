| operation | copies | moves |
|---|---:|---:|
| `Heavy b = a;` | 1 | 0 |
| `Heavy b = std::move(a);` | 0 | 1 |
| `swap(a, b);` | 0 | 3 |
| `Heavy h = makeOne();  // return by value` | 0 | 0 |
| `v.push_back(a);` | 1 | 0 |
| `v.push_back(std::move(a));` | 0 | 1 |
| `4 x v.emplace_back()  (the vector grows 1, 2, 4)` | 0 | 3 |
| `4 x emplace_back()`, move not noexcept | 3 | 0 |
| `vector<Heavy> w = v;  // 5 elements` | 5 | 0 |
| `vector<Heavy> w = std::move(v);` | 0 | 0 |
