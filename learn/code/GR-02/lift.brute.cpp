#include <bits/stdc++.h>
using namespace std;
int main() {
    int L, a, b, u, d; scanf("%d %d %d %d %d", &L, &a, &b, &u, &d);
    const int INF = 1e9;
    vector<int> t(L + 1, INF); t[a] = 0;
    for (bool ch = true; ch;) {
        ch = false;
        for (int x = 1; x <= L; ++x) if (t[x] < INF) {
            if (x + u <= L && t[x] + 1 < t[x + u]) { t[x + u] = t[x] + 1; ch = true; }
            if (x - d >= 1 && t[x] + 1 < t[x - d]) { t[x - d] = t[x] + 1; ch = true; }
        }
    }
    printf("%d\n", t[b] >= INF ? -1 : t[b]);
}
