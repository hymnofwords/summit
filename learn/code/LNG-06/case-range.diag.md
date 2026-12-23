```output
case-range.cpp: In function 'int main()':
case-range.cpp:7:9: warning: range expressions in switch statements are non-standard [-Wpedantic]
    7 |         case 9 ... 10: cout << "A\n"; break;
      |         ^~~~
case-range.cpp:8:9: warning: range expressions in switch statements are non-standard [-Wpedantic]
    8 |         case 7 ... 8: cout << "B\n"; break;
      |         ^~~~
```
