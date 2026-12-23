#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<int, 2>> e(m);
    for (auto& r : e) scanf("%d %d", &r[0], &r[1]);
    for (int k = 1; k <= m; ++k) {                          // try every split of the players into two sides
        bool possible = false;
        for (int mask = 0; mask < (1 << n) && !possible; ++mask) {
            bool ok = true;
            for (int i = 0; i < k; ++i) if (((mask >> (e[i][0] - 1)) & 1) == ((mask >> (e[i][1] - 1)) & 1)) ok = false;
            possible = ok;
        }
        if (!possible) { printf("%d\n", k); return 0; }
    }
    puts("0");
}
