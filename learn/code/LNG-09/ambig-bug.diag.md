```output
ambig-bug.cpp: In function 'int main()':
ambig-bug.cpp:9:9: error: call of overloaded 'show(int, int)' is ambiguous
    9 |     show(0, 0);  // neither (int, double) nor (double, int) is strictly better!
      |     ~~~~^~~~~~
ambig-bug.cpp:9:9: note: there are 2 candidates
ambig-bug.cpp:5:6: note: candidate 1: 'void show(int, double)'
    5 | void show(int a, double b) { cout << a << ' ' << b << '\n'; }
      |      ^~~~
ambig-bug.cpp:6:6: note: candidate 2: 'void show(double, int)'
    6 | void show(double a, int b) { cout << a << ' ' << b << '\n'; }
      |      ^~~~
```
