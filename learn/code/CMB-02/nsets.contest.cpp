#include <bits/stdc++.h>
using namespace std;
int main() {
    long long N; int k;
    cin >> N >> k;
    vector<long long> d(k);
    for (auto& x : d) cin >> x;
    // [region snippet]
    function<long long(int, long long)> go = [&](int i, long long l) -> long long {
        if (i == k) return N / l;
        long long res = go(i + 1, l), step = d[i] / gcd(l, d[i]);
        if (step <= N / l) res -= go(i + 1, l * step);     // a branch that exceeds N is dropped whole
        return res;
    };
    long long ans = N ? go(0, 1) : 0;
    // [endregion]
    cout << ans << "\n";
}
