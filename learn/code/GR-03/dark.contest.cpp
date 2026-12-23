// Dark corners, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, w;
    scanf("%d %d", &h, &w);
    vector<string> g(h);
    char buf[2005];
    for (auto& row : g) { scanf("%s", buf); row = buf; }
    // [region snippet]
    vector<int> dist(h * w, -1), q;
    for (int i = 0; i < h * w; ++i)
        if (g[i / w][i % w] == 'L') dist[i] = 0, q.push_back(i);
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    for (size_t head = 0; head < q.size(); ++head) {
        int r = q[head] / w, c = q[head] % w;
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] == '#' || dist[nr * w + nc] >= 0) continue;
            dist[nr * w + nc] = dist[q[head]] + 1;
            q.push_back(nr * w + nc);
        }
    }
    // [endregion]
    int worst = 0, dark = 0;
    for (int i = 0; i < h * w; ++i) {
        if (g[i / w][i % w] == '#') continue;
        if (dist[i] < 0) ++dark; else worst = max(worst, dist[i]);
    }
    printf("%d %d\n", worst, dark);
}
