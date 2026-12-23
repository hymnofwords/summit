```output
dangling-pointer.cpp: In function 'int* pickBest(int, int)':
dangling-pointer.cpp:6:12: warning: address of local variable 'best' returned [-Wreturn-local-addr]
    6 |     return &best;                        // best dies at the closing brace
      |            ^~~~~
dangling-pointer.cpp:5:9: note: declared here
    5 |     int best = a > b ? a : b;
      |         ^~~~
```
