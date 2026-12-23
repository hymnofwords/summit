```output
rettype-bug.cpp:3:8: error: ambiguating new declaration of 'double pick()'
    3 | double pick() { return 1.5; }
      |        ^~~~
rettype-bug.cpp:2:5: note: old declaration 'int pick()'
    2 | int pick() { return 1; }
      |     ^~~~
```
