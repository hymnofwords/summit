```output
default-ambig-bug.cpp: In function 'int main()':
default-ambig-bug.cpp:6:15: error: call of overloaded 'add(int)' is ambiguous
    6 |     return add(5);
      |            ~~~^~~
default-ambig-bug.cpp:6:15: note: there are 2 candidates
default-ambig-bug.cpp:2:5: note: candidate 1: 'int add(int)'
    2 | int add(int a) { return a + 1; }
      |     ^~~
default-ambig-bug.cpp:3:5: note: candidate 2: 'int add(int, int)'
    3 | int add(int a, int b = 1) { return a + b; }
      |     ^~~
```
