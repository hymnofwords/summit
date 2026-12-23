#include <bits/stdc++.h>
using namespace std;
// Work done by the size-bounded merge of the tree knapsack (cur table of a towns times child table of b towns, both cut at k).
// Counts the inner-loop steps for several shapes and several k, n = 4000, and compares with n * k and with n * n.
int main() {
    mt19937_64 rng(20270505);
    int n = 4000;
    auto build = [&](int mode) {
        vector<int> p(n, 0);
        for (int i = 1; i < n; ++i) {
            if (mode == 0) p[i] = i - 1;                               // chain
            else if (mode == 1) p[i] = 0;                              // star
            else if (mode == 2) p[i] = (i - 1) / 2;                    // complete binary tree
            else if (mode == 3) p[i] = (int)(rng() % i);               // random
            else p[i] = i < n / 2 ? i - 1 : (i - n / 2) % (n / 2);     // broom: long chain then a fan near its start
        }
        return p;
    };
    const char* names[] = {"chain", "star", "complete binary tree", "random", "chain of 2000 and a bushy end"};
    printf("| shape | k | merge steps | n * k | steps / (n * k) | steps without the cut at k, n(n-1)/2 |\n|:---|---:|---:|---:|---:|---:|\n");
    for (int mode : {0, 1, 2, 3, 4}) {
        vector<int> par = build(mode);
        vector<vector<int>> kids(n);
        for (int i = 1; i < n; ++i) kids[par[i]].push_back(i);
        for (int k : {10, 100, 1000}) {
            vector<int> len(n, 0);                                     // table length (size of the table minus 1, at most k)
            long long steps = 0;
            for (int v = n - 1; v >= 0; --v) {
                int cur = 1;
                for (int c : kids[v]) {
                    for (int a = 1; a <= cur; ++a)
                        for (int b = 1; b <= len[c] && a + b <= k; ++b) ++steps;
                    cur = min(cur + len[c], k);
                }
                len[v] = cur;
            }
            printf("| %s | %d | %lld | %lld | %.2f | %lld |\n", names[mode], k, steps, (long long)n * k, (double)steps / ((double)n * k), (long long)n * (n - 1) / 2);
        }
    }
}
