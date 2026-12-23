#include <bits/stdc++.h>
using namespace std;
// Second-best price: 1-2 (2), 2-3 (2), 1-3 (5), 3-4 (1). Prices of trips from town 1.
int main() {
    struct E { int a, b, w; };
    vector<E> es = {{1, 2, 2}, {2, 3, 2}, {1, 3, 5}, {3, 4, 1}};
    int n = 4;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (auto e : es) { adj[e.a].push_back({e.b, e.w}); adj[e.b].push_back({e.a, e.w}); }
    const long long INF = LLONG_MAX / 4;
    vector<long long> a(n + 1, INF), b(n + 1, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> heap;
    a[1] = 0; heap.push({0, 1});
    auto fmt = [&](long long x) { return x >= INF ? string("-") : to_string(x); };
    printf("Roads: 1 2 2, 2 3 2, 1 3 5, 3 4 1. A trip may reuse roads. For each town the table keeps the best and the second-best price (best/second).\n\n| step | taken | updates | best/second of towns 1 to 4 |\n|:---:|:---:|:---|:---|\n");
    int step = 0;
    while (!heap.empty()) {
        auto [d, v] = heap.top(); heap.pop();
        if (d != a[v] && d != b[v]) continue;
        string what;
        for (auto [u, w] : adj[v]) {
            long long nd = d + w;
            if (nd < a[u]) { b[u] = a[u]; a[u] = nd; heap.push({nd, u}); what += (what.empty() ? "" : "; ") + string("town ") + to_string(u) + " best " + to_string(nd); }
            else if (nd > a[u] && nd < b[u]) { b[u] = nd; heap.push({nd, u}); what += (what.empty() ? "" : "; ") + string("town ") + to_string(u) + " second " + to_string(nd); }
        }
        string st; for (int x = 1; x <= n; ++x) st += fmt(a[x]) + "/" + fmt(b[x]) + "  ";
        printf("| %d | %lld at town %d | %s | %s |\n", ++step, d, v, what.empty() ? "nothing" : what.c_str(), st.c_str());
    }
    printf("\nThe cheapest trip from 1 to 4 costs 5 (1-2-3-4). The second-best price is 6 (1-3-4 costs 6 as well). The towns 1 and 2 show how a second price can come from walking a road forth and back: town 1 gets second price 4, which is 1-2-1.\n");
}
