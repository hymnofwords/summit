#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto& row : c) for (auto& x : row) cin >> x;
    // [region snippet]
    vector<long long> memo(1 << n, LLONG_MIN);
    function<long long(int)> go = [&](int left) -> long long {   // left: people still to pair
        if (!left) return 0;
        long long& r = memo[left];
        if (r != LLONG_MIN) return r;
        int i = __builtin_ctz(left);
        for (int rest = left & (left - 1); rest; rest &= rest - 1) {
            int j = __builtin_ctz(rest);
            r = max(r, c[i][j] + go(left ^ 1 << i ^ 1 << j));
        }
        return r;
    };
    // [endregion]
    cout << go((1 << n) - 1) << "\n";
}
