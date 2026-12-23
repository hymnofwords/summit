```output
repair-warn.cpp: In function 'int main()':
repair-warn.cpp:14:34: warning: 'empty' may be used uninitialized [-Wmaybe-uninitialized]
   14 |         if (bottle[i] == 0) empty++;
      |                             ~~~~~^~
repair-warn.cpp:11:9: note: 'empty' was declared here
   11 |     int empty;
      |         ^~~~~
```
