```output
case-var.cpp: In function 'int main()':
case-var.cpp:8:14: error: the value of 'limit' is not usable in a constant expression
    8 |         case limit: cout << "at the limit\n"; break;
      |              ^~~~~
case-var.cpp:5:9: note: 'int limit' is not const
    5 |     int limit, x;
      |         ^~~~~
compilation terminated due to -fmax-errors=1.
```
