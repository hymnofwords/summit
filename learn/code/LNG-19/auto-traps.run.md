```output
a has 0 elements, b has 1
auto wrong = a.size() - b.size();      -> 18446744073709551615
auto right = (long long)a.size() - (long long)b.size();  -> -1

three numbers of 2000000000
auto total = 0;   int sum overflowed: yes
auto safe = 0LL;  sum = 6000000000

vector<bool>: sizeof(auto x = flags[0]) = 16, sizeof(bool) = 1
after flags[0] = true: bool copy = 0, auto copy = 1
```

Exit code: 0
