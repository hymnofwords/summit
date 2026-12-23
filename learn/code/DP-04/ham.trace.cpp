#include <bits/stdc++.h>
using namespace std;
int main() {
    int e[6][2] = {{0, 1}, {0, 2}, {1, 2}, {2, 1}, {1, 3}, {2, 3}};
    long long dp[16][4] = {}; dp[1][0] = 1;
    printf("Flights 0 to 1, 0 to 2, 1 to 2, 2 to 1, 1 to 3, 2 to 3. Start 0, end 3.\n\n| visited | ends at | routes |\n|:---|:---:|:---:|\n| {0} | 0 | 1 |\n");
    for (int m = 3; m < 16; m += 2) for (int v = 1; v < 4; ++v) {
        if (!(m >> v & 1) || (v == 3 && m != 15)) continue;
        for (auto& x : e) if (x[1] == v) dp[m][v] += dp[m ^ 1 << v][x[0]];
        if ((m >> 3 & 1) && m != 15) continue;
        string s = "{0"; for (int u = 1; u < 4; ++u) if (m >> u & 1) s += ", " + to_string(u); s += "}";
        printf("| %s | %d | %lld |\n", s.c_str(), v, dp[m][v]);
    }
    printf("\nThere are %lld routes through every town once: 0 1 2 3 and 0 2 1 3.\n", dp[15][3]);
}
