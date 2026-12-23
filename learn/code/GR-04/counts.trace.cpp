#include <bits/stdc++.h>
using namespace std;
// Counting cheapest routes: 1-2 (1), 1-3 (1), 2-4 (1), 3-4 (1), 4-5 (2), 2-5 (4), 3-5 (5).
int main() {
    struct E { int a, b, w; };
    vector<E> es = {{1, 2, 1}, {1, 3, 1}, {2, 4, 1}, {3, 4, 1}, {4, 5, 2}, {2, 5, 4}, {3, 5, 5}};
    int n = 5;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (auto e : es) { adj[e.a].push_back({e.b, e.w}); adj[e.b].push_back({e.a, e.w}); }
    vector<long long> dist(n + 1, LLONG_MAX), ways(n + 1, 0);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> heap;
    dist[1] = 0; ways[1] = 1; heap.push({0, 1});
    printf("Roads (town town length): 1 2 1, 1 3 1, 2 4 1, 3 4 1, 4 5 2, 2 5 4, 3 5 5. Start at town 1.\n\n| step | settled | look at each road | distance and number of cheapest routes afterwards (towns 1 to 5) |\n|:---:|:---:|:---|:---|\n");
    int step = 0;
    while (!heap.empty()) {
        auto [d, v] = heap.top(); heap.pop();
        if (d > dist[v]) continue;
        string what;
        for (auto [u, w] : adj[v]) {
            string tag;
            if (d + w < dist[u]) { dist[u] = d + w; ways[u] = ways[v]; heap.push({dist[u], u}); tag = "better, ways = " + to_string(ways[u]); }
            else if (d + w == dist[u]) { ways[u] += ways[v]; tag = "tie, ways = " + to_string(ways[u]); }
            else tag = "worse";
            what += (what.empty() ? "" : "; ") + to_string(v) + "-" + to_string(u) + " " + tag;
        }
        string st;
        for (int x = 1; x <= n; ++x) st += (dist[x] == LLONG_MAX ? string("inf") : to_string(dist[x])) + "/" + to_string(ways[x]) + (x < n ? "  " : "");
        printf("| %d | %d (at %lld) | %s | %s |\n", ++step, v, d, what.c_str(), st.c_str());
    }
    printf("\nEach entry is distance/ways. Town 4 is reached at distance 2 along two equal routes, through town 2 and through town 3, so it ends with 2 ways. Town 5 is then reached from town 4 at distance 4 with 2 ways, and the direct roads (cost 5 and 6) are worse. The answer for town 5 is 4 with 2 cheapest routes.\n");
}
