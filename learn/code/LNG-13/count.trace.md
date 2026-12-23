| after this line | owners | int alive? |
|---|---:|---|
| `auto a = make_shared<int>(42);` | 1 | yes |
| `auto b = a;` | 2 | yes |
| `a.reset();` | 1 | yes |
| `b = nullptr;` | 0 | no |
