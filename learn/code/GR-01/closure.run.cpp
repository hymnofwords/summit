#include <bits/stdc++.h>
using namespace std;
// Who can reach whom on 200 nodes: updates made by the plain triple loop and by the bitset version, and a check that the answers agree.
int main() {
    printf("| edges | pairs that can reach each other | cell tests, triple loop | row ORs of 4 words each, bitset version | agree |\n|---:|---:|---:|---:|:---:|\n");
    const int n = 200;
    for (int m : {150, 300, 600}) {
        mt19937_64 rng(9 + m);
        vector<bitset<200>> fast(n);
        vector<vector<char>> slow(n, vector<char>(n, 0));
        for (int i = 0; i < n; ++i) { fast[i][i] = 1; slow[i][i] = 1; }
        for (int i = 0; i < m; ++i) { int u = rng() % n, v = rng() % n; fast[u][v] = 1; slow[u][v] = 1; }
        long long cells = 0, ors = 0;
        for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) { ++cells; if (slow[i][k] && slow[k][j]) slow[i][j] = 1; }
        for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) if (fast[i][k]) { fast[i] |= fast[k]; ++ors; }
        long long pairs = 0; bool same = true;
        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) { pairs += slow[i][j]; same &= (slow[i][j] == (char)fast[i][j]); }
        printf("| %d | %lld | %lld | %lld | %s |\n", m, pairs, cells, ors, same ? "yes" : "NO");
    }
}
