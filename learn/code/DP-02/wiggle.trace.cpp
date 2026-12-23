#include <bits/stdc++.h>
using namespace std;
int main() {
    int m = 4, d = 1;
    vector<int> a = {2, 0, 0, 3, 0};
    vector<long long> ways(m + 1, 0);
    printf("Array 2 0 0 3 0 (0 = free), values 1 to %d, neighbours differ by at most %d. `ways[v]` = number of fillings of the prefix whose last value is v.\n\n| position | known value | ways[1] | ways[2] | ways[3] | ways[4] | total |\n|:---:|:---:|:---:|:---:|:---:|:---:|:---:|\n", m, d);
    for (size_t i = 0; i < a.size(); ++i) {
        vector<long long> next(m + 1, 0);
        for (int v = 1; v <= m; ++v) {
            if (a[i] && a[i] != v) continue;
            if (i == 0) next[v] = 1;
            else for (int u = max(1, v - d); u <= min(m, v + d); ++u) next[v] += ways[u];
        }
        ways.swap(next);
        long long tot = 0;
        for (int v = 1; v <= m; ++v) tot += ways[v];
        printf("| %zu | %s | %lld | %lld | %lld | %lld | %lld |\n", i + 1, a[i] ? to_string(a[i]).c_str() : "free", ways[1], ways[2], ways[3], ways[4], tot);
    }
}
