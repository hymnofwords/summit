```output
endl.cpp: In function 'int main()':
endl.cpp:5:14: error: expected unqualified-id before '\xa'
    5 | #define endl '\n'
      |              ^~~~
endl.cpp:9:30: note: in expansion of macro 'endl'
    9 |     cout << "second" << std::endl;
      |                              ^~~~
```
