// Input: H W K, then K blocked cells (row col, 1-based, distinct, not the start or end). Output: right/down paths from (1,1) to (H,W) avoiding them, mod 1e9+7.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
struct Choose {
    vector<long long> f, inv;
    Choose(int n) : f(n + 1, 1), inv(n + 1, 1) {
        for (int i = 1; i <= n; ++i) f[i] = f[i - 1] * i % MOD;
        inv[n] = power(f[n], MOD - 2);
        for (int i = n; i > 0; --i) inv[i - 1] = inv[i] * i % MOD;
    }
    long long operator()(int n, int k) const { return k < 0 || k > n ? 0 : f[n] * inv[k] % MOD * inv[n - k] % MOD; }
};
// [region solve]
long long avoidingPaths(int H, int W, vector<pair<int, int>> bad) {
    Choose C(H + W);
    auto ways = [&](pair<int, int> a, pair<int, int> b) -> long long {
        int down = b.first - a.first, right = b.second - a.second;
        return down < 0 || right < 0 ? 0 : C(down + right, down);
    };
    sort(bad.begin(), bad.end());                  // anything that can reach a cell comes before it
    bad.push_back({H, W});                         // the goal, treated like one more cell
    vector<long long> first(bad.size());           // paths whose first blocked cell is this one
    for (size_t i = 0; i < bad.size(); ++i) {
        first[i] = ways({1, 1}, bad[i]);
        for (size_t j = 0; j < i; ++j)
            first[i] = (first[i] - first[j] * ways(bad[j], bad[i])) % MOD;
        first[i] = (first[i] + MOD) % MOD;
    }
    return first.back();
}
// [endregion]
int main() {
    int H, W, K;
    cin >> H >> W >> K;
    vector<pair<int, int>> bad(K);
    for (auto& [r, c] : bad) cin >> r >> c;
    cout << avoidingPaths(H, W, bad) << "\n";
}
