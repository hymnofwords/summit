```output
month-bug.cpp: In function 'int main()':
month-bug.cpp:11:18: warning: this statement may fall through [-Wimplicit-fallthrough=]
   11 |             days = 30;
      |             ~~~~~^~~~
month-bug.cpp:12:9: note: here
   12 |         case 2:
      |         ^~~~
month-bug.cpp:13:18: warning: this statement may fall through [-Wimplicit-fallthrough=]
   13 |             days = 28;
      |             ~~~~~^~~~
month-bug.cpp:14:9: note: here
   14 |         default:
      |         ^~~~~~~
```
