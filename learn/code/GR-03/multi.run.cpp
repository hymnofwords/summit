#include <bits/stdc++.h>
using namespace std;
// One search from all lamps against a separate search from every lamp, on an open 400 by 400 grid:
// the number of cell visits (a cell is visited each time it is taken from a queue).
int main() {
    const int H = 400, W = 400;
    mt19937_64 rng(11);
    const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
    printf("| lamps | one search from all lamps (cell visits) | a separate search from every lamp (cell visits) | ratio |\n|---:|---:|---:|---:|\n");
    for (int k : {1, 4, 16, 64, 256}) {
        vector<int> lamps;
        set<int> chosen;
        while ((int)chosen.size() < k) chosen.insert(rng() % (H * W));
        lamps.assign(chosen.begin(), chosen.end());
        auto bfs = [&](const vector<int>& src) {
            vector<int> dist(H * W, -1), q;
            for (int s : src) dist[s] = 0, q.push_back(s);
            for (size_t head = 0; head < q.size(); ++head) {
                int r = q[head] / W, c = q[head] % W;
                for (int d = 0; d < 4; ++d) {
                    int nr = r + DR[d], nc = c + DC[d];
                    if (nr < 0 || nr >= H || nc < 0 || nc >= W || dist[nr * W + nc] >= 0) continue;
                    dist[nr * W + nc] = dist[q[head]] + 1; q.push_back(nr * W + nc);
                }
            }
            return (long long)q.size();
        };
        long long once = bfs(lamps), many = 0;
        for (int s : lamps) many += bfs({s});
        printf("| %d | %lld | %lld | %.1f |\n", k, once, many, (double)many / once);
    }
    printf("\nThe single search visits every cell once however many lamps there are. Separate searches repeat the whole grid for each lamp, so the work grows with the number of lamps.\n");
}
