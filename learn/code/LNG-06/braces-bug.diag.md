```output
braces-bug.cpp: In function 'int main()':
braces-bug.cpp:7:5: warning: this 'if' clause does not guard... [-Wmisleading-indentation]
    7 |     if (stock == 0)
      |     ^~
braces-bug.cpp:9:9: note: ...this statement, but the latter is misleadingly indented as if it were guarded by the 'if'
    9 |         cout << "order more\n";        // looks inside the if, runs every time
      |         ^~~~
```
