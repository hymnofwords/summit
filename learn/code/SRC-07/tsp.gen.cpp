#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 275604541 + 9);
    int n = 2 + rng() % 7, hi = rng() % 3 == 0 ? 3 : rng() % 2 ? 20 : 1000, sym = rng() % 2;
    vector<vector<int>> d(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) if (i != j) d[i][j] = (sym && j < i) ? d[j][i] : 1 + rng() % hi;
    printf("%d\n", n);
    for (auto& row : d) { for (int j = 0; j < n; ++j) printf("%d%c", row[j], j + 1 < n ? ' ' : '\n'); }
}
