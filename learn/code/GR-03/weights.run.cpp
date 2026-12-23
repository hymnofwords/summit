#include <bits/stdc++.h>
using namespace std;
// Random graphs with free and paid edges.
// Part 1: how often an ordinary breadth-first search that counts every edge as 1 gives the wrong distances.
// Part 2: how many times a node is taken from the deque by the 0-1 rule (free edge to the front, paid edge to the back)
// compared with putting every node at the back and re-queuing on improvement.
int main() {
    mt19937_64 rng(21);
    auto build = [&](int n, int m, int freePct, vector<array<int, 3>>& es) {
        vector<vector<pair<int, int>>> adj(n + 1);
        for (int i = 0; i < m; ++i) { int a = 1 + rng() % n, b = 1 + rng() % n, c = (int)(rng() % 100) < freePct ? 0 : 1; adj[a].push_back({b, c}); es.push_back({a, b, c}); }
        return adj;
    };
    auto run = [&](const vector<vector<pair<int, int>>>& adj, int mode, long long& pops) {   // mode 0: every edge costs 1, 1: all pushes at the back, 2: 0-1 BFS
        int n = adj.size() - 1;
        vector<long long> d(n + 1, LLONG_MAX); deque<int> dq = {1}; d[1] = 0;
        while (!dq.empty()) {
            int v = dq.front(); dq.pop_front(); ++pops;
            for (auto [u, c] : adj[v]) {
                int cost = mode == 0 ? 1 : c;
                if (d[v] + cost < d[u]) { d[u] = d[v] + cost; if (cost == 0 && mode == 2) dq.push_front(u); else dq.push_back(u); }
            }
        }
        return d;
    };
    printf("| free edges (share of all edges) | graphs tried | ordinary BFS gives wrong distances | 0-1 BFS gives wrong distances |\n|---:|---:|---:|---:|\n");
    for (int freePct : {10, 30, 50, 70, 90}) {
        int tried = 3000, badPlain = 0, badGood = 0;
        for (int t = 0; t < tried; ++t) {
            int n = 2 + rng() % 9, m = rng() % 24;
            vector<array<int, 3>> es;
            auto adj = build(n, m, freePct, es);
            vector<long long> bf(n + 1, LLONG_MAX); bf[1] = 0;
            for (int it = 0; it <= n; ++it) for (auto& e : es) if (bf[e[0]] != LLONG_MAX && bf[e[0]] + e[2] < bf[e[1]]) bf[e[1]] = bf[e[0]] + e[2];
            long long p = 0;
            badPlain += run(adj, 0, p) != bf; badGood += run(adj, 2, p) != bf;
        }
        printf("| %d%% | %d | %d | %d |\n", freePct, tried, badPlain, badGood);
    }
    printf("\n| nodes | edges | free edges | times a node is taken, 0-1 rule | times a node is taken, everything at the back |\n|---:|---:|---:|---:|---:|\n");
    for (int freePct : {20, 50, 80}) {
        int n = 100000, m = 400000;
        vector<array<int, 3>> es;
        auto adj = build(n, m, freePct, es);
        long long popsGood = 0, popsBack = 0;
        auto a = run(adj, 2, popsGood), b = run(adj, 1, popsBack);
        printf("| %d | %d | %d%% | %lld | %lld |\n", n, m, freePct, popsGood, popsBack);
        if (a != b) printf("(the two searches disagree: this must never happen)\n");
    }
    printf("\nCounting every edge as 1 is wrong as soon as free edges exist. Putting every node at the back still ends with the right distances, because a node is queued again whenever it improves, but it may take nodes out of the queue more often. The 0-1 rule takes each node out about once.\n");
}
