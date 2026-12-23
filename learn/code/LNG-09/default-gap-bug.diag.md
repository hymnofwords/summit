```output
default-gap-bug.cpp:2:24: error: default argument missing for parameter 2 of 'int bad(int, int)'
    2 | int bad(int x = 1, int y) {
      |                    ~~~~^
default-gap-bug.cpp:2:13: note: ...following parameter 1 which has a default argument
    2 | int bad(int x = 1, int y) {
      |         ~~~~^~~~~
```
