// LNG-06.03 Check: an if chain in __int128, with whole division written as in C++ (towards zero).
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long a, b; char op; cin >> a >> op >> b;
    __int128 x = a, y = b, r;
    if (op == '+') r = x + y;
    else if (op == '-') r = x - y;
    else if (op == '*') r = x * y;
    else if (op == '/' || op == '%') {
        if (y == 0) { cout << "DIVISION BY ZERO\n"; return 0; }
        __int128 q = (x < 0 ? -x : x) / (y < 0 ? -y : y);
        if ((x < 0) != (y < 0)) q = -q;
        r = op == '/' ? q : x - q * y;
    } else { cout << "UNKNOWN OPERATOR\n"; return 0; }
    cout << (long long)r << "\n";
}
