#include <bits/stdc++.h>
using namespace std;
int main() {
    int L, a, b, u, d; scanf("%d %d %d %d %d", &L, &a, &b, &u, &d);
    const int INF = 1e9;
    vector<int> t(L + 1, INF); t[b] = 0;                 // distance from every floor TO b, by repeated relaxation
    for (bool ch = true; ch;) {
        ch = false;
        for (int x = 1; x <= L; ++x) {
            if (x + u <= L && t[x + u] < INF && t[x + u] + 1 < t[x]) { t[x] = t[x + u] + 1; ch = true; }
            if (x - d >= 1 && t[x - d] < INF && t[x - d] + 1 < t[x]) { t[x] = t[x - d] + 1; ch = true; }
        }
    }
    if (t[a] >= INF) { puts("-1"); return 0; }
    printf("%d\n", t[a]);
    int x = a; printf("%d", x);
    while (x != b) {
        int best = INF;
        for (int y : {x - d, x + u}) if (y >= 1 && y <= L && t[y] == t[x] - 1) best = min(best, y);
        x = best; printf(" %d", x);
    }
    puts("");
}
