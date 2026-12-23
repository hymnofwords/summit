// Reference by a different method: a floating-point estimate, then exact correction with 128-bit products.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        long long N; cin >> N;
        long long x = (long long)sqrtl((long double)N);
        while (x > 0 && (__int128)x * x > N) x--;
        while ((__int128)(x + 1) * (x + 1) <= N) x++;
        cout << x << '\n';
    }
}
