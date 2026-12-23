```output
case-jump.cpp: In function 'int main()':
case-jump.cpp:12:14: error: jump to case label
   12 |         case '*':
      |              ^~~
case-jump.cpp:9:23: note:   crosses initialization of 'long long int sum'
    9 |             long long sum = a + b;
      |                       ^~~
```
