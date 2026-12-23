#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b, c, limit;
    cin >> a >> b >> c >> limit;
    // count the divisors instead of testing for factors: prime means exactly two divisors
    for (long long n = 0; n <= limit; ++n) {
        long long v = a * n * n + b * n + c;
        int divisors = 0;
        for (long long d = 1; d <= v; ++d)
            if (v % d == 0) ++divisors;
        if (divisors != 2) { cout << n << "\n"; return 0; }
    }
    cout << -1 << "\n";
}
