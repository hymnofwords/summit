```output
dangling-ref.cpp: In function 'int& badRef(int)':
dangling-ref.cpp:7:12: error: reference to local variable 'tmp' returned [-Werror=return-local-addr]
    7 |     return tmp;  // tmp dies the instant badRef returns!
      |            ^~~
dangling-ref.cpp:6:9: note: declared here
    6 |     int tmp = x + 1;
      |         ^~~
cc1plus.exe: some warnings being treated as errors
```
