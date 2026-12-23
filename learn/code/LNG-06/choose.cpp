// LNG-06.04 Four ways to write a choice of a value.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region choose]
    int a = 5;
    long long b = 3000000000LL;
    cout << max<long long>(a, b) << "\n";     // name the type
    cout << max((long long)a, b) << "\n";     // or make both the same
    int x = -8;
    cout << (x < 0 ? -x : x) << " " << abs(x) << "\n";
    int p = 4, q = 9;
    cout << (p < q ? -1 : p > q ? 1 : 0) << "\n";   // a chain: -1, 0 or 1
    // [endregion]
}
