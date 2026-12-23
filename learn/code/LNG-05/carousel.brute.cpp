// LNG-05.02 Check: moves horse by horse; long rides are shortened with 128-bit floor division.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k, h, m; cin >> k >> h >> m;
    if (abs(m) > 1'000'000) {
        __int128 rounds = m / k; m = (long long)(m - rounds * k);
    }
    if (abs(m) <= 1'000'000) {
        while (m > 0) { h++; m--; if (h > k) h = 1; }
        while (m < 0) { h--; m++; if (h < 1) h = k; }
        cout << h << "\n";
    } else {
        __int128 p = (__int128)h + m;
        while (p > k) p -= k;
        while (p < 1) p += k;
        cout << (long long)p << "\n";
    }
}
