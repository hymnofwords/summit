#include <bits/stdc++.h>
using namespace std;
// Triangles: how many matrix cells the plain triple loop reads, against how many 64-bit words the bitset version touches.
int main() {
    printf("| nodes | edges | triangles | cells read by the triple loop | words ANDed by the bitset version | both agree |\n|---:|---:|---:|---:|---:|:---:|\n");
    for (int n : {100, 200, 300}) {
        mt19937_64 rng(5 + n);
        vector<vector<char>> a(n, vector<char>(n, 0));
        vector<bitset<300>> row(n);
        vector<pair<int, int>> e;
        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) if (rng() % 10 < 3) { a[i][j] = a[j][i] = 1; row[i][j] = row[j][i] = 1; e.push_back({i, j}); }
        long long cells = 0, t1 = 0;
        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) { ++cells; if (!a[i][j]) continue; for (int k = j + 1; k < n; ++k) { cells += 2; if (a[i][k] && a[j][k]) ++t1; } }
        long long words = 0, t2 = 0;
        for (auto [u, v] : e) { words += (n + 63) / 64; t2 += (row[u] & row[v]).count(); }
        t2 /= 3;
        printf("| %d | %d | %lld | %lld | %lld | %s |\n", n, (int)e.size(), t1, cells, words, t1 == t2 ? "yes" : "NO");
    }
}
