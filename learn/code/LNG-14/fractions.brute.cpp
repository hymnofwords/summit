#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<__int128> a(n), b(n);
    for (int i = 0; i < n; ++i) { long long x, y; cin >> x >> y; a[i] = x; b[i] = y; }
    for (int i = 0; i < n; ++i) {
        bool ok = true;                    // a/b <= c/d  <=>  (a*d - c*b) * (b*d) <= 0
        for (int j = 0; j < n; ++j) {
            __int128 diff = a[i] * b[j] - a[j] * b[i];
            bool neg = (b[i] < 0) != (b[j] < 0);
            if (neg ? diff < 0 : diff > 0) ok = false;
        }
        if (ok) { cout << i + 1 << "\n"; return 0; }
    }
}
