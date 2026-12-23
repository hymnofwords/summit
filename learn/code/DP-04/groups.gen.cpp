#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % 8;
    vector<vector<int>> c(n, vector<int>(n));
    for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) c[i][j] = -30 + (int)(rng() % 61);
    for (int i = 0; i < n; ++i) for (int j = 0; j < i; ++j) c[i][j] = c[j][i];
    printf("%d\n", n);
    for (auto& row : c) { for (int x : row) printf("%d ", x); printf("\n"); }
}
