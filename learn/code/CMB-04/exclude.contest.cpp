#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// how many x in [1, n] are divisible by none of the numbers in d
long long countFree(long long n, const vector<long long>& d) {
    int k = d.size();
    long long total = 0;
    for (int mask = 0; mask < (1 << k); ++mask) {
        long long l = 1;
        for (int i = 0; i < k && l <= n; ++i)
            if (mask >> i & 1) {
                long long step = d[i] / gcd(l, d[i]);
                l = step > n / l ? n + 1 : l * step;      // stop growing once past n
            }
        long long here = n / l;
        total += __builtin_popcount(mask) % 2 ? -here : here;
    }
    return total;
}
// [endregion]
int main() {
    long long n;
    int k;
    cin >> n >> k;
    vector<long long> d(k);
    for (auto& x : d) cin >> x;
    cout << countFree(n, d) << "\n";
}
