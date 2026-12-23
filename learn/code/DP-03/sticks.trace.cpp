#include <bits/stdc++.h>
using namespace std;
// Stick of length 10, marks at 2, 4, 7. Walls 0, 2, 4, 7, 10. cost[i][j] and the best first cut.
int main() {
    vector<int> pos = {0, 2, 4, 7, 10};
    int m = pos.size();
    vector<vector<long long>> cost(m, vector<long long>(m, 0)), pick(m, vector<long long>(m, -1));
    printf("Walls at positions 0, 2, 4, 7, 10 (wall numbers 0 to 4). cost[i][j] = cheapest way to make all the cuts strictly between wall i and wall j.\n\n");
    printf("| piece | length | first cut at | cost of the two parts | cost[i][j] |\n|:---:|:---:|:---:|:---:|:---:|\n");
    for (int gap = 2; gap < m; ++gap)
        for (int i = 0; i + gap < m; ++i) {
            int j = i + gap;
            long long best = LLONG_MAX; int arg = -1;
            string tries;
            for (int mid = i + 1; mid < j; ++mid) {
                long long v = cost[i][mid] + cost[mid][j];
                tries += "at " + to_string(pos[mid]) + ": " + to_string(cost[i][mid]) + "+" + to_string(cost[mid][j]) + "=" + to_string(v) + (mid + 1 < j ? "; " : "");
                if (v < best) best = v, arg = mid;
            }
            cost[i][j] = best + pos[j] - pos[i];
            pick[i][j] = arg;
            printf("| %d..%d (%d to %d) | %d | %s | best %lld at %d | **%lld** |\n", i, j, pos[i], pos[j], pos[j] - pos[i], tries.c_str(), best, pos[arg], cost[i][j]);
        }
    printf("\nAnswer: %lld. The best order of cuts, read from the choices:\n\n", cost[0][m - 1]);
    function<void(int, int, int)> walk = [&](int i, int j, int depth) {
        if (j - i < 2) return;
        int mid = pick[i][j];
        printf("- %scut at %d the piece from %d to %d (cost %d)\n", string(depth * 2, ' ').c_str(), pos[mid], pos[i], pos[j], pos[j] - pos[i]);
        walk(i, mid, depth + 1);
        walk(mid, j, depth + 1);
    };
    walk(0, m - 1, 0);
}
