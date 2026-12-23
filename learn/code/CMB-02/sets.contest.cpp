#include <bits/stdc++.h>
using namespace std;
int main() {
    long long N, d[3];
    cin >> N >> d[0] >> d[1] >> d[2];
    // [region snippet]
    long long ans = 0;
    for (int s = 1; s < 8; ++s) {
        long long l = 1;
        for (int i = 0; i < 3; ++i) if (s >> i & 1) l = lcm(l, d[i]);
        ans += (__builtin_popcount(s) % 2 ? 1 : -1) * (N / l);
    }
    // [endregion]
    cout << ans << "\n";
}
