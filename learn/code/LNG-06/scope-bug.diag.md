```output
scope-bug.cpp: In function 'int main()':
scope-bug.cpp:9:13: error: unused variable 'cents' [-Werror=unused-variable]
    9 |         int cents = 450;
      |             ^~~~~
scope-bug.cpp:11:13: error: unused variable 'cents' [-Werror=unused-variable]
   11 |         int cents = 790;
      |             ^~~~~
scope-bug.cpp:13:13: error: 'cents' was not declared in this scope
   13 |     cout << cents << "\n";
      |             ^~~~~
cc1plus.exe: all warnings being treated as errors
```
