```output
import-std.cpp:1:1: error: 'import' does not name a type
    1 | import std;      // the C++23 way to get the whole standard library
      | ^~~~~~
import-std.cpp:1:1: note: C++20 'import' only available with '-fmodules', which is not yet enabled with '-std=c++20'
import-std.cpp: In function 'int main()':
import-std.cpp:4:10: error: 'cout' is not a member of 'std'
    4 |     std::cout << "Hello, World!\n";
      |          ^~~~
import-std.cpp:1:1: note: 'std::cout' is defined in header '<iostream>'; this is probably fixable by adding '#include <iostream>'
  +++ |+#include <iostream>
    1 | import std;      // the C++23 way to get the whole standard library
```
