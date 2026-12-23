// Reference by a different method: solve k(k+1)/2 >= N with the quadratic formula, then correct exactly.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        long long N; cin >> N;
        long long k = (long long)((sqrtl(8.0L * N + 1) - 1) / 2);
        auto T = [](long long r) { return (__int128)r * (r + 1) / 2; };
        while (k > 0 && T(k - 1) >= N) k--;
        while (T(k) < N) k++;
        cout << k << '\n';
    }
}
