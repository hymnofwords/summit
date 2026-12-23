#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
// [region snippet]
// strings of length n over the first k letters that contain none of the patterns, modulo 1e9 + 7
ll countAvoiding(int n, int k, const vector<string>& pats) {
    vector<array<int, 26>> go(1);
    vector<int> fail(1, 0), bad(1, 0);
    go[0].fill(0);
    for (const string& p : pats) {                       // build the trie; 0 means no child yet
        int v = 0;
        for (char ch : p) {
            int c = ch - 'a';
            if (!go[v][c]) {
                go[v][c] = go.size();
                go.push_back({});
                go.back().fill(0);
                fail.push_back(0), bad.push_back(0);
            }
            v = go[v][c];
        }
        bad[v] = 1;
    }
    queue<int> q;
    for (int c = 0; c < 26; ++c)
        if (go[0][c]) q.push(go[0][c]);
    while (!q.empty()) {                                 // breadth first: shorter states are complete
        int v = q.front();
        q.pop();
        bad[v] |= bad[fail[v]];                          // a suffix of v is a pattern
        for (int c = 0; c < 26; ++c) {
            int u = go[v][c];
            if (u) fail[u] = go[fail[v]][c], q.push(u);
            else go[v][c] = go[fail[v]][c];
        }
    }
    vector<ll> dp(go.size(), 0);
    dp[0] = 1;
    for (int i = 0; i < n; ++i) {
        vector<ll> nx(go.size(), 0);
        for (int v = 0; v < (int)go.size(); ++v)
            if (dp[v])
                for (int c = 0; c < k; ++c) {
                    int u = go[v][c];
                    if (!bad[u]) nx[u] = (nx[u] + dp[v]) % 1000000007;
                }
        dp = nx;
    }
    return accumulate(dp.begin(), dp.end(), 0LL) % 1000000007;
}
// [endregion]
int main() {
    int n, k, m;
    cin >> n >> k >> m;
    vector<string> p(m);
    for (auto& x : p) cin >> x;
    cout << countAvoiding(n, k, p) << "\n";
}
