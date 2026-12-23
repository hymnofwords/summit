```output
uninit-bug.cpp: In function 'int main()':
uninit-bug.cpp:6:26: warning: 'total' is used uninitialized [-Wuninitialized]
    6 |     cout << total + 5 << "\n";
      |                          ^~~~
uninit-bug.cpp:5:9: note: 'total' was declared here
    5 |     int total;
      |         ^~~~~
```
