#include <bits/stdc++.h>
using namespace std;
const vector<pair<int, int>> E = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {5, 6}, {5, 7}, {3, 8}, {8, 9}};
const int N = 9;
vector<vector<int>> g(N + 1);
int main() {
    for (auto [a, b] : E) g[a].push_back(b), g[b].push_back(a);
    for (int v = 1; v <= N; ++v) sort(g[v].begin(), g[v].end());
    vector<int> par(N + 1, 0), ord = {1}, sz(N + 1, 1);
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
    for (int i = N - 1; i > 0; --i) sz[par[ord[i]]] += sz[ord[i]];
    printf("Pairs of towns whose path goes through a town (ends included). Remove the town and look at the pieces left: pairs in different pieces, plus the %d pairs that have the town as an end.\n\n", N - 1);
    printf("| town | piece sizes after removing it | pairs in different pieces | plus %d | pairs through the town |\n|:---:|:---|:---:|:---:|:---:|\n", N - 1);
    long long best = -1;
    int who = 0;
    for (int v = 1; v <= N; ++v) {
        string ps;
        long long sq = 0;
        for (int c : g[v]) {
            long long s = c == par[v] ? N - sz[v] : sz[c];
            ps += (ps.empty() ? "" : ", ") + to_string(s);
            sq += s * s;
        }
        long long across = ((long long)(N - 1) * (N - 1) - sq) / 2;
        printf("| %d | %s | %lld | %d | %lld |\n", v, ps.c_str(), across, N - 1, across + N - 1);
        if (across + N - 1 > best) best = across + N - 1, who = v;
    }
    printf("\nThe busiest town is %d with %lld pairs.\n\n", who, best);
    // thirds
    printf("Now pairs whose distance is a multiple of 3. For each town the table keeps three counts: towns in its subtree at distance 0, 1, 2 (mod 3) from it. Children are merged one at a time (in increasing order of the child's number, parent processed after all children).\n\n");
    printf("| step | child c merged into parent v | counts of v before (r=0,1,2) | counts of c as seen from v | pairs found | counts of v after |\n|:---:|:---|:---|:---|:---:|:---|\n");
    vector<array<long long, 3>> c(N + 1, array<long long, 3>{1, 0, 0});
    long long ans = 0;
    int step = 0;
    auto show = [](const array<long long, 3>& a) { return to_string(a[0]) + ", " + to_string(a[1]) + ", " + to_string(a[2]); };
    for (int i = N - 1; i > 0; --i) {
        int u = ord[i], v = par[u];
        array<long long, 3> s = {c[u][2], c[u][0], c[u][1]};
        long long found = 0;
        for (int r = 0; r < 3; ++r) found += c[v][r] * s[(3 - r) % 3];
        auto before = c[v];
        for (int r = 0; r < 3; ++r) c[v][r] += s[r];
        ans += found;
        printf("| %d | %d into %d | %s | %s | %lld | %s |\n", ++step, u, v, show(before).c_str(), show(s).c_str(), found, show(c[v]).c_str());
    }
    printf("\nThe pairs found add up to %lld. (The distances 3 and 6 occur: for example towns 4 and 3 are 3 roads apart, and 6 and 9 are 6 apart.)\n", ans);
}
