#include <bits/stdc++.h>
using namespace std;
int main() {
    int d[4][4] = {{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}};
    int dp[16][4]; for (auto& r : dp) for (int& x : r) x = 10000;
    dp[1][0] = 0;
    printf("Four towns, start at town 0. Each row is one finished state.\n\n| visited | at | cheapest | came from |\n|:---|:---:|:---:|:---:|\n| {0} | 0 | 0 | |\n");
    for (int size = 2; size <= 4; ++size)
        for (int m = 1; m < 16; m += 2) {
            if (__builtin_popcount(m) != size) continue;
            for (int v = 1; v < 4; ++v) {
                if (!(m >> v & 1)) continue;
                int from = -1;
                for (int u = 0; u < 4; ++u) if (m >> u & 1 && u != v && dp[m ^ 1 << v][u] + d[u][v] < dp[m][v]) dp[m][v] = dp[m ^ 1 << v][u] + d[u][v], from = u;
                string s = "{0"; for (int u = 1; u < 4; ++u) if (m >> u & 1) s += ", " + to_string(u); s += "}";
                printf("| %s | %d | %d | %d |\n", s.c_str(), v, dp[m][v], from);
            }
        }
    int best = 10000; for (int v = 1; v < 4; ++v) best = min(best, dp[15][v] + d[v][0]);
    printf("\nClosing the loop: %d + %d, %d + %d, %d + %d. The shortest tour is %d.\n", dp[15][1], d[1][0], dp[15][2], d[2][0], dp[15][3], d[3][0], best);
}
