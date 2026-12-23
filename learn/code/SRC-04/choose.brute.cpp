#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k, m;
    scanf("%d %d %d", &n, &k, &m);
    vector<vector<int>> good;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) != k) continue;
        vector<int> v;
        int s = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) { v.push_back(i + 1); s += i + 1; }
        if (s % m == 0) good.push_back(v);
    }
    printf("%zu\n", good.size());
    if (good.empty()) { puts("-1"); return 0; }
    sort(good.begin(), good.end());
    for (int i = 0; i < k; ++i) printf("%d%c", good[0][i], i + 1 < k ? ' ' : '\n');
}
