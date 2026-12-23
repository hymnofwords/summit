#include <bits/stdc++.h>
using namespace std;
// How deep does a depth-first search go? Task i must come before task i + 1 with probability p, else before a random later task within 3 steps.
int main() {
    mt19937_64 rng(20270411);
    printf("| tasks n | chain pattern | deepest path of the search | share of n |\n|---:|:---|---:|---:|\n");
    for (int n : {1000, 10000, 100000, 1000000}) {
        for (int pattern = 0; pattern < 2; ++pattern) {
            vector<vector<int>> after(n);
            for (int i = 0; i + 1 < n; ++i) {
                if (pattern == 0) after[i].push_back(i + 1);                               // a single long chain
                else after[i].push_back(i + 1 + (int)(rng() % min(3, n - i - 1)));         // a random mix of short forward steps
            }
            vector<int> next(n, 0), stack;
            vector<bool> seen(n, false);
            size_t deepest = 0;
            for (int s = 0; s < n; ++s) {
                if (seen[s]) continue;
                seen[s] = true;
                stack.push_back(s);
                while (!stack.empty()) {
                    deepest = max(deepest, stack.size());
                    int u = stack.back();
                    if (next[u] < (int)after[u].size()) {
                        int v = after[u][next[u]++];
                        if (!seen[v]) seen[v] = true, stack.push_back(v);
                    } else stack.pop_back();
                }
            }
            printf("| %d | %s | %zu | %.0f%% |\n", n, pattern == 0 ? "one chain" : "random short forward steps", deepest, 100.0 * deepest / n);
        }
    }
}
