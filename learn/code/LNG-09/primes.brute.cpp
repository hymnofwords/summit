#include <cmath>
#include <iostream>
using namespace std;

int main() {
    int q;
    cin >> q;
    while (q--) {
        long long x; cin >> x;
        bool ok = x >= 2;
        if (ok) {
            long long r = (long long)sqrt((long double)x);
            while ((r + 1) * (r + 1) <= x) r++;
            while (r * r > x) r--;
            for (long long d = 2; d <= r; d++) {
                if (x % d == 0) { ok = false; break; }
            }
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }
}
