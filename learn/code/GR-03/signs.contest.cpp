// Signposts, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, w;
    scanf("%d %d", &h, &w);
    vector<string> g(h);
    char buf[2005];
    for (auto& row : g) { scanf("%s", buf); row = buf; }
    // [region snippet]
    string name = "UDLR";
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    vector<int> dist(h * w, INT_MAX);
    deque<int> dq = {0};
    dist[0] = 0;
    while (!dq.empty()) {
        int v = dq.front();
        dq.pop_front();
        for (int d = 0; d < 4; ++d) {
            int nr = v / w + dr[d], nc = v % w + dc[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
            int cost = g[v / w][v % w] != name[d], u = nr * w + nc;
            if (dist[v] + cost < dist[u]) {
                dist[u] = dist[v] + cost;
                if (cost) dq.push_back(u); else dq.push_front(u);
            }
        }
    }
    // [endregion]
    printf("%d\n", dist[h * w - 1]);
}
