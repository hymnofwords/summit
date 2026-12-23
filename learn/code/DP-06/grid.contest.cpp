#include <bits/stdc++.h>
using namespace std;
// [region snippet]
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; for (b %= MOD; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
// monotone paths from (1,1) to (h,w) that avoid every blocked cell
long long countPaths(int h, int w, vector<pair<int, int>> blocked) {
    int top = h + w;
    vector<long long> f(top + 1, 1), inv(top + 1, 1);
    for (int i = 1; i <= top; ++i) f[i] = f[i - 1] * i % MOD;
    inv[top] = power(f[top], MOD - 2);
    for (int i = top; i > 0; --i) inv[i - 1] = inv[i] * i % MOD;
    auto ways = [&](int dr, int dc) { return f[dr + dc] * inv[dr] % MOD * inv[dc] % MOD; };
    blocked.push_back({h, w});                          // the goal is treated as the last "obstacle"
    sort(blocked.begin(), blocked.end());
    int m = blocked.size();
    vector<long long> first(m);                         // paths whose first blocked cell is i
    for (int i = 0; i < m; ++i) {
        auto [r, c] = blocked[i];
        first[i] = ways(r - 1, c - 1);
        for (int j = 0; j < i; ++j) {
            auto [pr, pc] = blocked[j];
            if (pr <= r && pc <= c)
                first[i] = (first[i] - first[j] * ways(r - pr, c - pc)) % MOD;
        }
        first[i] = (first[i] + MOD) % MOD;
    }
    return first[m - 1];
}
// [endregion]
int main() {
    int h, w, n;
    cin >> h >> w >> n;
    vector<pair<int, int>> b(n);
    for (auto& [r, c] : b) cin >> r >> c;
    cout << countPaths(h, w, b) << "\n";
}
