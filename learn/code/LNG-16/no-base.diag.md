```output
no-base.cpp: In function 'long long int sumTo(int)':
no-base.cpp:4:11: warning: infinite recursion detected [-Winfinite-recursion]
    4 | long long sumTo(int n) {
      |           ^~~~~
no-base.cpp:5:21: note: recursive call
    5 |     return n + sumTo(n - 1);               // no base case: nothing ever stops the calls
      |                ~~~~~^~~~~~~
```
