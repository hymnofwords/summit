// LNG-05.05 Several boxes at once.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region chain]
    int a, b, c;
    a = b = c = 0;                 // read from the right: a = (b = (c = 0))
    c += 4;
    cout << a << b << c << "\n";
    // [endregion]
}
