// LNG-05.01 Check: adds page by page; long chapters in pairs, with 128 bits.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b; cin >> a >> b;
    if (b - a <= 2'000'000) {
        long long n = 0, s = 0;
        for (long long p = a; p <= b; p++) { n++; s += p; }
        cout << n << " " << s << "\n";
    } else {
        __int128 s = 0, n = b - a + 1;
        s = (__int128)n * a + n * (n - 1) / 2;
        cout << (long long)n << " " << (long long)s << "\n";
    }
}
