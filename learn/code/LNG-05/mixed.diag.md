```output
mixed.cpp: In function 'int main()':
mixed.cpp:8:15: warning: suggest parentheses around comparison in operand of '&' [-Wparentheses]
    8 |     if (n & 1 == 0) cout << "even\n";
      |             ~~^~~~
mixed.cpp:9:28: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
    9 |     if (weekend || holiday && rain) cout << "stay at home\n";
      |                    ~~~~~~~~^~~~~~~
```
