| call | value | T deduced as |
|---|---|---|
| `largest(vector<int>{3, 9, 2})` | 9 | int |
| `largest(vector<double>{0.5, 2.5})` | 2.5 | double |
| `largest(vector<string>{"b", "z", "a"})` | z | std::string |
| `addMixed(1, 2.5)` | 3.5 | int + double gives double |
| `addMixed(1, 2LL)` | 3 | int + long long gives long long |
| `addMixed('a', 1)` | 98 | char + int gives int |
