```output
warnings.cpp: In function 'int countAbove(const std::vector<int>&, int)':
warnings.cpp:6:23: warning: comparison of integer expressions of different signedness: 'int' and 'std::vector<int>::size_type' {aka 'long long unsigned int'} [-Wsign-compare]
    6 |     for (int i = 0; i < marks.size(); i++)
      |                     ~~^~~~~~~~~~~~~~
warnings.cpp:8:1: warning: no return statement in function returning non-void [-Wreturn-type]
    8 | }
      | ^
warnings.cpp: In function 'int main()':
warnings.cpp:23:13: warning: declaration of 'n' shadows a previous local [-Wshadow]
   23 |         int n = marks[i];
      |             ^
warnings.cpp:17:9: note: shadowed declaration is here
   17 |     int n;
      |         ^
warnings.cpp:21:9: warning: unused variable 'best' [-Wunused-variable]
   21 |     int best = 0;
      |         ^~~~
warnings.cpp: In function 'int sumOf(const std::vector<int>&)':
warnings.cpp:12:31: warning: 'total' may be used uninitialized [-Wmaybe-uninitialized]
   12 |     for (int x : marks) total += x;
      |                         ~~~~~~^~~~
warnings.cpp:11:9: note: 'total' was declared here
   11 |     int total;
      |         ^~~~~
```
