#include <bits/stdc++.h>
using namespace std;
const vector<pair<int, int>> E = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {5, 6}, {5, 7}, {3, 8}, {8, 9}};
const int N = 9;
const long long VAL[N + 1] = {0, 5, 4, 3, 6, 2, 5, 3, 4, 6};
vector<vector<int>> g(N + 1);
int main() {
    for (auto [a, b] : E) g[a].push_back(b), g[b].push_back(a);
    for (int v = 1; v <= N; ++v) sort(g[v].begin(), g[v].end());
    vector<int> par(N + 1, 0), ord = {1};
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
    printf("Town values: 1:5, 2:4, 3:3, 4:6, 5:2, 6:5, 7:3, 8:4, 9:6. Choose towns, no two joined by a road, with the largest total value. `take` = best total in the subtree when the town is chosen, `skip` = best total when it is not.\n\n");
    printf("| town | value | take (own value + skip of each child) | skip (best of take or skip for each child) |\n|:---:|:---:|:---|:---|\n");
    vector<long long> take(N + 1), skip(N + 1, 0);
    for (int i = N - 1; i >= 0; --i) {
        int v = ord[i];
        take[v] = VAL[v];
        string t = to_string(VAL[v]), s;
        for (int c : g[v]) {
            if (c == par[v]) continue;
            take[v] += skip[c];
            skip[v] += max(take[c], skip[c]);
            t += " + " + to_string(skip[c]);
            s += (s.empty() ? "" : " + ") + to_string(max(take[c], skip[c]));
        }
        printf("| %d | %lld | %s = %lld | %s%lld |\n", v, VAL[v], t.c_str(), take[v], s.empty() ? "" : (s + " = ").c_str(), skip[v]);
    }
    printf("\nAt the root the larger of take (%lld) and skip (%lld) is %lld. The set behind it is towns 1, 4, 6, 7 and 9: values 5 + 6 + 5 + 3 + 6 = 25. No two of them share a road.\n\n", take[1], skip[1], max(take[1], skip[1]));
    // lamps
    const long long INF = 1000000000;
    vector<long long> lit(N + 1), below(N + 1), hungry(N + 1);
    printf("Now lamps: the fewest lamps so that every town has a lamp or a neighbour with a lamp. Three situations for each town: `lamp` = it has a lamp, `below` = no lamp but a child has one, `hungry` = no lamp and no child has one (its parent must light it). 'inf' means impossible.\n\n");
    printf("| town | children | lamp | below | hungry |\n|:---:|:---|:---:|:---:|:---:|\n");
    auto f = [&](long long x) { return x >= INF ? string("inf") : to_string(x); };
    for (int i = N - 1; i >= 0; --i) {
        int v = ord[i];
        long long sl = 1, sh = 0, sc = 0, ex = INF;
        bool kid = false;
        string kids;
        for (int c : g[v]) {
            if (c == par[v]) continue;
            kid = true;
            kids += (kids.empty() ? "" : ", ") + to_string(c);
            sl += min({lit[c], below[c], hungry[c]});
            sh += below[c];
            long long ch = min(lit[c], below[c]);
            sc += ch;
            ex = min(ex, lit[c] - ch);
        }
        lit[v] = min(sl, INF), hungry[v] = min(sh, INF), below[v] = kid ? min(sc + ex, INF) : INF;
        printf("| %d | %s | %s | %s | %s |\n", v, kids.empty() ? "none" : kids.c_str(), f(lit[v]).c_str(), f(below[v]).c_str(), f(hungry[v]).c_str());
    }
    printf("\nAt the root the root is lit either by its own lamp (%lld) or from below (%lld), so the fewest lamps is %lld. One choice: lamps at towns 2, 5 and 8.\n", lit[1], below[1], min(lit[1], below[1]));
}
