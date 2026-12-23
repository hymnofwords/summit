#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k;
    cin >> n >> k;
    vector<int> memo(1 << n, -1);
    function<bool(int)> win = [&](int mask) -> bool {
        if (memo[mask] >= 0) return memo[mask];
        bool w = false;
        for (int s = 0; s < n && !w; ++s) {
            int take = 0;
            for (int len = 1; len <= k && len <= n; ++len) {
                int bit = 1 << ((s + len - 1) % n);
                if (!(mask & bit)) break;
                take |= bit;
                if (!win(mask ^ take)) { w = true; break; }
            }
        }
        memo[mask] = w;
        return w;
    };
    cout << (win((1 << n) - 1) ? "First" : "Second") << "\n";
}
