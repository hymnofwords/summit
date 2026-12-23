// Who can reach whom, contest version: with bitset rows the two inner loops become one OR of 64 columns at a time.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);
    // [region snippet]
    vector<bitset<200>> reach(n);
    for (int i = 0; i < n; ++i) reach[i][i] = 1;
    for (int i = 0; i < m; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        reach[u - 1][v - 1] = 1;
    }
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            if (reach[i][k]) reach[i] |= reach[k];                 // everything k reaches, i reaches too
    // [endregion]
    string out;
    for (int i = 0; i < q; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        out += reach[a - 1][b - 1] ? "YES\n" : "NO\n";
    }
    fputs(out.c_str(), stdout);
}
