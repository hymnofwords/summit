#include <bits/stdc++.h>
using namespace std;
// Floyd-Warshall on 4 towns: one-way roads 1>2 (3), 2>3 (-1), 3>4 (2), 1>4 (9), 4>2 (5).
int main() {
    const long long INF = LLONG_MAX / 4;
    int n = 4;
    vector<vector<long long>> d(n, vector<long long>(n, INF));
    for (int i = 0; i < n; ++i) d[i][i] = 0;
    d[0][1] = 3; d[1][2] = -1; d[2][3] = 2; d[0][3] = 9; d[3][1] = 5;
    auto show = [&](const string& title) {
        printf("%s\n\n| from \\ to | 1 | 2 | 3 | 4 |\n|:---:|:---:|:---:|:---:|:---:|\n", title.c_str());
        for (int i = 0; i < n; ++i) { printf("| %d |", i + 1); for (int j = 0; j < n; ++j) printf(" %s |", d[i][j] >= INF ? "-" : to_string(d[i][j]).c_str()); printf("\n"); }
        printf("\n");
    };
    printf("One-way roads (from to cost): 1 2 3, 2 3 -1, 3 4 2, 1 4 9, 4 2 5. A dash means no route yet.\n\n");
    show("Start: only single roads.");
    for (int k = 0; k < n; ++k) {
        string changes;
        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j)
            if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j]) { d[i][j] = d[i][k] + d[k][j]; changes += to_string(i + 1) + ">" + to_string(j + 1) + "=" + to_string(d[i][j]) + " "; }
        show("After round " + to_string(k + 1) + " (town " + to_string(k + 1) + " allowed as a stop). Improved: " + (changes.empty() ? "nothing" : changes));
    }
    printf("The best route from town 1 to town 4 costs 4: first to 2 (3), then to 3 (-1), then to 4 (2). It needed towns 2 and 3 as stops, and round 3 is the one that found it, because by then 1>3 was known from round 2. The diagonal entries are all 0, so there is no negative cycle. The loop 2>3>4>2 costs 6.\n");
}
