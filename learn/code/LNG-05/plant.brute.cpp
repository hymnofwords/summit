// LNG-05.05 Check: adds one millimetre at a time while it still fits into the growth.
#include <bits/stdc++.h>
using namespace std;

int main() {
    __int128 h; long long x, p, w; cin >> x >> p >> w; h = x;
    for (; w > 0; w--) {
        __int128 low = 0, high = h;
        while (low < high) { __int128 mid = (low + high + 1) / 2; if (mid * 100 <= h * p) low = mid; else high = mid - 1; }
        h += low;
    }
    cout << (long long)h << "\n";
}
