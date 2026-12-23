```output
operation                                         million per second
add / xor in a loop                                             1549
array read, front to back                                       5468
array read, random place (64 MiB)                                 11
x * 31 + i, then % m (run-time m)                                210
vector push_back                                                 573
sort, counted as n log2 n steps                                  396
unordered_set insert                                               6
set insert                                                         3
map<string, int> update                                            3
```

Exit code: 0
