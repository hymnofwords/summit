#include <bits/stdc++.h>
using namespace std;
int main() {
    const int I = 999;
    int g[3][3] = {{I, 4, 9}, {I, I, 3}, {1, I, I}}, r[3][3];
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) { r[i][j] = I; for (int t = 0; t < 3; ++t) r[i][j] = min(r[i][j], g[i][t] + g[t][j]); }
    printf("Roads 1-2 cost 4, 1-3 cost 9, 2-3 cost 3, 3-1 cost 1. Cheapest with exactly two roads.\n\n| from, to | via 1 | via 2 | via 3 | best |\n|:---:|:---:|:---:|:---:|:---:|\n");
    auto show = [](int x) { return x >= 999 ? string("-") : to_string(x); };
    for (auto [i, j] : vector<pair<int, int>>{{0, 2}, {0, 0}, {1, 0}, {2, 1}})
        printf("| %d, %d | %s | %s | %s | %s |\n", i + 1, j + 1, show(g[i][0] + g[0][j]).c_str(), show(g[i][1] + g[1][j]).c_str(), show(g[i][2] + g[2][j]).c_str(), show(r[i][j]).c_str());
}
