#include <bits/stdc++.h>
using namespace std;
// [region solve]
long long bestGrouping(const vector<vector<long long>>& s) {
    int n = s.size();
    vector<long long> value(1 << n, 0);            // value[g]: sum of s[i][j] over pairs inside group g
    for (int g = 1; g < (1 << n); ++g) {
        int low = __builtin_ctz(g), rest = g & (g - 1);
        value[g] = value[rest];
        for (int j = 0; j < n; ++j)
            if (rest >> j & 1) value[g] += s[low][j];
    }
    vector<long long> best(1 << n, LLONG_MIN);
    best[0] = 0;
    for (int mask = 1; mask < (1 << n); ++mask)
        for (int g = mask; g; g = (g - 1) & mask)          // every non-empty submask
            best[mask] = max(best[mask], value[g] + best[mask ^ g]);
    return best.back();
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto& row : c) for (auto& x : row) cin >> x;
    cout << bestGrouping(c) << "\n";
}
