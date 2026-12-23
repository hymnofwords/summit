// Brute for "Blinking lights": counts moments one by one when n is small; otherwise computes the
// lcm in 128-bit arithmetic, where it cannot overflow.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while (t--) {
        long long a, b, n;
        cin >> a >> b >> n;
        if (n <= 100000) {
            long long c = 0;
            for (long long m = 1; m <= n; m++) if (m % a == 0 && m % b == 0) c++;
            cout << c << "\n";
        } else {
            __int128 l = (__int128)(a / gcd(a, b)) * b;
            cout << (l > n ? 0LL : (long long)(n / l)) << "\n";
        }
    }
}
