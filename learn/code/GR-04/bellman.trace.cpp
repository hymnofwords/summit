#include <bits/stdc++.h>
using namespace std;
// Bellman-Ford on 4 towns with a negative road, then with a negative cycle added.
int main() {
    struct A { int a, b, c; };
    auto run = [&](vector<A> arrows, int n) {
        const long long INF = LLONG_MAX / 4;
        vector<long long> d(n + 1, INF); d[1] = 0;
        printf("| round | distances of towns 1 to %d after the round | roads that improved something |\n|:---:|:---|:---|\n", n);
        printf("| 0 | %s | start |\n", [&] { string s; for (int v = 1; v <= n; ++v) s += (d[v] >= INF ? string("inf") : to_string(d[v])) + " "; return s; }().c_str());
        for (int round = 1; round <= n; ++round) {
            string who; bool changed = false;
            for (auto x : arrows) if (d[x.a] < INF && d[x.a] + x.c < d[x.b]) { d[x.b] = d[x.a] + x.c; changed = true; who += to_string(x.a) + ">" + to_string(x.b) + " "; }
            string s; for (int v = 1; v <= n; ++v) s += (d[v] >= INF ? string("inf") : to_string(d[v])) + " ";
            printf("| %d | %s | %s |\n", round, s.c_str(), changed ? who.c_str() : "none: stop");
            if (!changed) return true;
        }
        return false;
    };
    printf("Part 1. One-way roads in the order they are checked: 3>4 (1), 2>3 (-3), 1>3 (2), 1>2 (4). Start at town 1.\n\n");
    bool ok = run({{3, 4, 1}, {2, 3, -3}, {1, 3, 2}, {1, 2, 4}}, 4);
    printf("\nThe distances settle after round %s: the roads were listed against the flow, so each round moves the news one road further. No improvement in the last round, so there is no negative cycle (%s).\n\n", "3", ok ? "answer: none" : "answer: cycle");
    printf("Part 2. The same roads plus 3>2 (1). The loop 2 > 3 > 2 costs -3 + 1 = -2 each time round.\n\n");
    bool ok2 = run({{3, 4, 1}, {2, 3, -3}, {1, 3, 2}, {1, 2, 4}, {3, 2, 1}}, 4);
    printf("\nNothing stops: in round 4 (round n) something still improves, so a negative cycle can be reached from town 1 (%s).\n", ok2 ? "answer: none" : "answer: cycle");
}
