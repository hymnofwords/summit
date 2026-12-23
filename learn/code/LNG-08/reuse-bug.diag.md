```output
reuse-bug.cpp: In function 'int main()':
reuse-bug.cpp:9:18: warning: declaration of 'i' shadows a previous local [-Wshadow]
    9 |         for (int i = 0; i < n; i++) {  // shadows outer i!
      |                  ^
reuse-bug.cpp:8:14: note: shadowed declaration is here
    8 |     for (int i = 0; i < n; i++) {
      |              ^
```
