```output
chain-bug.cpp: In function 'int main()':
chain-bug.cpp:7:46: warning: comparison of constant '10' with boolean expression is always true [-Wbool-compare]
    7 |     for (int x : {-5, 5, 50}) cout << (0 < x < 10) << " ";
      |                                        ~~~~~~^~~~
chain-bug.cpp:7:42: warning: comparisons like 'X<=Y<=Z' do not have their mathematical meaning [-Wparentheses]
    7 |     for (int x : {-5, 5, 50}) cout << (0 < x < 10) << " ";
      |                                        ~~^~~
```
