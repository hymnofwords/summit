```output
rvalue-ref-bug.cpp: In function 'int main()':
rvalue-ref-bug.cpp:10:11: error: cannot bind non-const lvalue reference of type 'int&' to an rvalue of type 'int'
   10 |     reset(4);
      |           ^
rvalue-ref-bug.cpp:5:17: note: initializing argument 1 of 'void reset(int&)'
    5 | void reset(int& x) {
      |            ~~~~~^
```
