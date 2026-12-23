#include <bits/stdc++.h>
using namespace std;
// A 60 by 60 grid with one wall in four cells, walked from the top left to the bottom right with at most k wall breaks.
// The number of states is cells times (k + 1); the search visits the states it needs.
int main() {
    const int H = 60, W = 60;
    mt19937_64 rng(31);
    vector<string> g(H, string(W, '.'));
    for (int r = 0; r < H; ++r) for (int c = 0; c < W; ++c) if (rng() % 4 == 0 && !(r == 0 && c == 0) && !(r == H - 1 && c == W - 1)) g[r][c] = '#';
    const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};
    printf("| breaks allowed k | states in all | states the search visited | fewest steps |\n|---:|---:|---:|---:|\n");
    for (int k : {0, 1, 2, 4, 8, 16}) {
        int K = k + 1;
        vector<int> dist(H * W * K, -1), q = {0};
        dist[0] = 0;
        int answer = -1;
        for (size_t head = 0; head < q.size(); ++head) {
            int s = q[head], used = s % K, cell = s / K, r = cell / W, c = cell % W;
            if (cell == H * W - 1 && answer < 0) answer = dist[s];
            for (int d = 0; d < 4; ++d) {
                int nr = r + DR[d], nc = c + DC[d];
                if (nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
                int nu = used + (g[nr][nc] == '#');
                if (nu > k) continue;
                int j = (nr * W + nc) * K + nu;
                if (dist[j] < 0) dist[j] = dist[s] + 1, q.push_back(j);
            }
        }
        printf("| %d | %d | %zu | %d |\n", k, H * W * K, q.size(), answer);
    }
    printf("\nThe state count grows in step with k, so a search over (cell, breaks used) costs about k + 1 times as much as a plain search. The answer can only get smaller, and it stops improving once a straight route exists.\n");
}
