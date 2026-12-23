// LNG-05.05 Trace: the right side is calculated first.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| Start | Line | Read as | Result |\n|---:|---|---|---:|\n";
    int x = 10;
    x *= 2 + 3; cout << "| 10 | `x *= 2 + 3;` | `x = x * (2 + 3);` | " << x << " |\n";
    x = 10; x = x * 2 + 3; cout << "| 10 | `x = x * 2 + 3;` | `x = (x * 2) + 3;` | " << x << " |\n";
    x = 10; x -= 4 - 1; cout << "| 10 | `x -= 4 - 1;` | `x = x - (4 - 1);` | " << x << " |\n";
    x = 10; x /= 3; cout << "| 10 | `x /= 3;` | `x = x / 3;` | " << x << " |\n";
    x = 10; x %= 3; cout << "| 10 | `x %= 3;` | `x = x % 3;` | " << x << " |\n";
}
