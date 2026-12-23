#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// strings of length n over the first k letters that never contain p, mod 1e9+7
ll countAvoiding(const string& p, int n, int k) {
    const ll MOD = 1000000007;
    int m = p.size();
    vector<int> fail(m, 0);
    for (int i = 1, j = 0; i < m; ++i) {
        while (j && p[i] != p[j]) j = fail[j - 1];
        if (p[i] == p[j]) ++j;
        fail[i] = j;
    }
    vector<vector<int>> go(m, vector<int>(k, 0));                // state: longest prefix of p that is a suffix
    for (int q = 0; q < m; ++q)
        for (int c = 0; c < k; ++c) {
            if (p[q] == char('a' + c)) go[q][c] = q + 1;
            else go[q][c] = q ? go[fail[q - 1]][c] : 0;
        }
    vector<ll> ways(m, 0);
    ways[0] = 1;
    while (n--) {
        vector<ll> next(m, 0);
        for (int q = 0; q < m; ++q)
            for (int c = 0; c < k; ++c)
                if (go[q][c] < m) next[go[q][c]] = (next[go[q][c]] + ways[q]) % MOD;   // state m is forbidden
        ways = next;
    }
    ll total = 0;
    for (ll w : ways) total = (total + w) % MOD;
    return total;
}
// [endregion]
int main() {
    string p;
    int n, k;
    cin >> p >> n >> k;
    cout << countAvoiding(p, n, k) << "\n";
}
