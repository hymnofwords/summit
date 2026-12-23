#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<vector<int>> d(n, vector<int>(n));
    for (auto& row : d) for (int& x : row) scanf("%d", &x);
    vector<int> p(n - 1);
    iota(p.begin(), p.end(), 1);
    int best = INT_MAX;
    do {
        int c = 0, at = 0;
        for (int v : p) { c += d[at][v]; at = v; }
        best = min(best, c + d[at][0]);
    } while (next_permutation(p.begin(), p.end()));
    printf("%d\n", best);
}
