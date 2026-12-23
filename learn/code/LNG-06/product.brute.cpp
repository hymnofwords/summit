// LNG-06.01 Check: multiplies in __int128, which holds 10^36.
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long a, b; cin >> a >> b;
    __int128 p = (__int128)a * b;
    cout << (p > 0 ? "positive" : p < 0 ? "negative" : "zero") << "\n";
}
