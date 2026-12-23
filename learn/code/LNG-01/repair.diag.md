```output
repair.cpp: In function 'int main()':
repair.cpp:5:5: error: expected initializer before 'std'
    5 |     std::cin >> n;
      |     ^~~
repair.cpp:6:10: error: 'vector' is not a member of 'std'
    6 |     std::vector<int> bottle(n);
      |          ^~~~~~
repair.cpp:2:1: note: 'std::vector' is defined in header '<vector>'; this is probably fixable by adding '#include <vector>'
    1 | #include <iostream>
  +++ |+#include <vector>
    2 | 
repair.cpp:6:17: error: expected primary-expression before 'int'
    6 |     std::vector<int> bottle(n);
      |                 ^~~
repair.cpp:7:25: error: 'n' was not declared in this scope
    7 |     for (int i = 0; i < n; i++) std::cin >> bottle[i];
      |                         ^
repair.cpp:7:45: error: 'bottle' was not declared in this scope
    7 |     for (int i = 0; i < n; i++) std::cin >> bottle[i];
      |                                             ^~~~~~
repair.cpp:11:26: error: 'n' was not declared in this scope
   11 |     for (int i = 0; i <= n; i++) {
      |                          ^
repair.cpp:12:18: error: 'bottle' was not declared in this scope
   12 |         total += bottle[i];
      |                  ^~~~~~
```
