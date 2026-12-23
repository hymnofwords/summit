// Cheapest hike, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, w;
    scanf("%d %d", &h, &w);
    vector<string> g(h);
    char buf[1100];
    for (auto& row : g) {
        scanf("%s", buf);
        row = buf;
    }
    // [region snippet]
    vector<int> dist(h * w, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();
        if (d > dist[v]) continue;
        for (int k = 0; k < 4; ++k) {
            int r = v / w + dr[k], c = v % w + dc[k];
            if (r < 0 || r >= h || c < 0 || c >= w) continue;
            int nd = d + g[r][c] - '0';
            if (nd < dist[r * w + c]) {
                dist[r * w + c] = nd;
                pq.push({nd, r * w + c});
            }
        }
    }
    // [endregion]
    printf("%d\n", dist[h * w - 1]);
}
