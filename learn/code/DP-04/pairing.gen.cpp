#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 2 * (1 + rng() % 5);
    vector<vector<int>> c(n, vector<int>(n));
    for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) c[i][j] = -15 + (int)(rng() % 56);
    for (int i = 0; i < n; ++i) for (int j = 0; j < i; ++j) c[i][j] = c[j][i];
    printf("%d\n", n);
    for (auto& row : c) { for (int x : row) printf("%d ", x); printf("\n"); }
}
