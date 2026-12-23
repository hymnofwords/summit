#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    const __int128 LIM = 1000000000000000000LL;
    while (t--) {
        long long a, b;
        cin >> a >> b;
        __int128 l = (__int128)(a / gcd(a, b)) * b;
        if (l > LIM) cout << "TOOBIG\n";
        else cout << (long long)l << "\n";
    }
    return 0;
}
