// Walls you may break, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, w, k;
    scanf("%d %d %d", &h, &w, &k);
    vector<string> g(h);
    char buf[2005];
    for (auto& row : g) { scanf("%s", buf); row = buf; }
    // [region snippet]
    int K = k + 1;
    vector<int> dist(h * w * K, -1), q = {0};
    dist[0] = 0;
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1}, answer = -1;
    for (size_t head = 0; head < q.size(); ++head) {
        int s = q[head], used = s % K, cell = s / K, r = cell / w, c = cell % w;
        if (cell == h * w - 1) { answer = dist[s]; break; }
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
            int nu = used + (g[nr][nc] == '#');
            if (nu > k) continue;
            int j = (nr * w + nc) * K + nu;
            if (dist[j] < 0) dist[j] = dist[s] + 1, q.push_back(j);
        }
    }
    // [endregion]
    printf("%d\n", answer);
}
