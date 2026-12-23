```output
warn-tour.cpp: In function 'int average(const std::vector<int>&)':
warn-tour.cpp:7:23: warning: comparison of integer expressions of different signedness: 'int' and 'std::vector<int>::size_type' {aka 'long long unsigned int'} [-Wsign-compare]
    7 |     for (int i = 0; i < a.size(); ++i)         // 1: signed against unsigned
      |                     ~~^~~~~~~~~~
warn-tour.cpp:9:15: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
    9 |     if (total = 0)                             // 2: assignment instead of ==
      |         ~~~~~~^~~
warn-tour.cpp:11:18: warning: conversion from 'std::vector<int>::size_type' {aka 'long long unsigned int'} to 'int' may change value [-Wconversion]
   11 |     return total / a.size();                   // 3: int divided by an unsigned size
      |            ~~~~~~^~~~~~~~~~
warn-tour.cpp: In function 'int main()':
warn-tour.cpp:28:19: warning: conversion from 'std::vector<int>::size_type' {aka 'long long unsigned int'} to 'int' may change value [-Wconversion]
   28 |     int n = a.size();
      |             ~~~~~~^~
warn-tour.cpp:29:14: warning: declaration of 'n' shadows a previous local [-Wshadow]
   29 |     for (int n = 0; n < 2; ++n)                // 7: hides the n above
      |              ^
warn-tour.cpp:28:9: note: shadowed declaration is here
   28 |     int n = a.size();
      |         ^
warn-tour.cpp:32:17: warning: conversion from 'long long int' to 'int' may change value [-Wconversion]
   32 |     int small = big;                           // 8: loses digits
      |                 ^~~
warn-tour.cpp:27:9: warning: unused variable 'unused' [-Wunused-variable]
   27 |     int unused = 7;                            // 6: never used
      |         ^~~~~~
warn-tour.cpp: In function 'int sign(int)':
warn-tour.cpp:23:1: warning: control reaches end of non-void function [-Wreturn-type]
   23 | }                                              // 5: no return on the path x == 0
      | ^
warn-tour.cpp: In function 'int pick(int)':
warn-tour.cpp:17:12: warning: 'result' may be used uninitialized [-Wmaybe-uninitialized]
   17 |     return result;
      |            ^~~~~~
warn-tour.cpp:15:9: note: 'result' was declared here
   15 |     int result;                                // 4: maybe never set
      |         ^~~~~~
```
