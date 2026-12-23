#include <bits/stdc++.h>
using namespace std;

bool isPrime(long long v) {
    if (v < 2) return false;                              // 0, 1 and negative numbers are not prime
    for (long long d = 2; d * d <= v; ++d)
        if (v % d == 0) return false;
    return true;
}

int main() {
    long long a, b, c, limit;
    cin >> a >> b >> c >> limit;
    // The smallest n in 0..limit with f(n) not prime, found by trying the n in increasing order.
    for (long long n = 0; n <= limit; ++n) {
        long long value = a * n * n + b * n + c;           // up to about 4 * 10^9: needs 64 bits
        if (!isPrime(value)) {
            cout << n << "\n";
            return 0;
        }
    }
    cout << -1 << "\n";
}
