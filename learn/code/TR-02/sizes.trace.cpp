#include <bits/stdc++.h>
using namespace std;
const vector<pair<int, int>> E = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {5, 6}, {5, 7}, {3, 8}, {8, 9}};
const int N = 9;
const long long VAL[N + 1] = {0, 5, -4, 3, 6, -2, 5, 3, -4, 6};
vector<vector<int>> g(N + 1);
int main() {
    for (auto [a, b] : E) g[a].push_back(b), g[b].push_back(a);
    for (int v = 1; v <= N; ++v) sort(g[v].begin(), g[v].end());
    vector<int> par(N + 1, 0), ord = {1}, sz(N + 1, 1), dep(N + 1, 0);
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], dep[v] = dep[ord[i]] + 1, ord.push_back(v);
    for (int i = N - 1; i > 0; --i) sz[par[ord[i]]] += sz[ord[i]];
    printf("Moving a warehouse along a road. Total distance from town 1 is the sum of the depths. Stepping from a parent p to its child v makes the size(v) towns below v one road nearer and the other n - size(v) towns one road further, so total(v) = total(p) + n - 2 * size(v).\n\n");
    vector<long long> tot(N + 1, 0);
    for (int v = 1; v <= N; ++v) tot[1] += dep[v];
    printf("| town | size of subtree | depth | step: n - 2 * size | total distance to all towns |\n|:---:|:---:|:---:|:---:|:---:|\n");
    printf("| 1 | %d | 0 | (root) | %lld |\n", sz[1], tot[1]);
    long long best = tot[1];
    int who = 1;
    for (int i = 1; i < N; ++i) {
        int v = ord[i];
        tot[v] = tot[par[v]] + N - 2 * sz[v];
        printf("| %d | %d | %d | %d | %lld |\n", v, sz[v], dep[v], N - 2 * sz[v], tot[v]);
        if (tot[v] < best) best = tot[v], who = v;
    }
    printf("\nThe smallest total is %lld, at town %d. A town with more than half of all towns below it (size above %.1f) is a better place than its parent.\n\n", best, who, N / 2.0);
    // knapsack
    const int K = 3;
    printf("Best connected group of exactly k = 3 towns with values 1:5, 2:-4, 3:3, 4:6, 5:-2, 6:5, 7:3, 8:-4, 9:6. `group[v][j]` = best total of a connected group of j towns inside the subtree of v that contains v; '-' means impossible.\n\n");
    printf("| town | size | group[v][1] | group[v][2] | group[v][3] | table length |\n|:---:|:---:|:---:|:---:|:---:|:---:|\n");
    const long long NONE = -(1LL << 60);
    vector<vector<long long>> dp(N + 1);
    long long ans = NONE;
    long long ops = 0;
    for (int i = N - 1; i >= 0; --i) {
        int v = ord[i];
        vector<long long> cur = {NONE, VAL[v]};
        for (int c : g[v]) {
            if (c == par[v]) continue;
            vector<long long> nxt(min((int)cur.size() + (int)dp[c].size() - 2, K) + 1, NONE);
            for (int a = 1; a < (int)cur.size(); ++a) {
                nxt[a] = max(nxt[a], cur[a]);
                for (int b = 1; b < (int)dp[c].size() && a + b <= K; ++b) ++ops, nxt[a + b] = max(nxt[a + b], cur[a] + dp[c][b]);
            }
            cur = nxt;
        }
        if ((int)cur.size() > K) ans = max(ans, cur[K]);
        dp[v] = cur;
        auto cell = [&](int j) { return j < (int)cur.size() && cur[j] > NONE ? to_string(cur[j]) : string("-"); };
        printf("| %d | %d | %s | %s | %s | %d |\n", v, sz[v], cell(1).c_str(), cell(2).c_str(), cell(3).c_str(), (int)cur.size());
    }
    printf("\nThe best group of 3 has total %lld: towns 1, 2 and 4, worth 5 - 4 + 6. It is the largest entry of the last column. The merge loops ran %lld times in all; a table never grows beyond k + 1 = %d entries, so the work stays near n * k.\n", ans, ops, K + 1);
}
