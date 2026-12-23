#include <bits/stdc++.h>
using namespace std;
// How deep can a tree of n = 200000 towns be? A recursive search needs one stack frame per level of depth.
// A frame of a typical depth-first search takes about 48 bytes; 1 MB is a common default stack, and many judges give more.
int main() {
    mt19937_64 rng(20270504);
    int n = 200000;
    printf("| shape (n = 200000) | depth of the deepest town | stack needed at 48 bytes a frame | fits a 1 MB stack? |\n|:---|---:|---:|:---|\n");
    auto row = [&](const char* name, const vector<int>& parent) {
        vector<int> dep(n, 0);
        int best = 0;
        for (int i = 1; i < n; ++i) dep[i] = dep[parent[i]] + 1, best = max(best, dep[i]);
        double mb = best * 48.0 / (1 << 20);
        printf("| %s | %d | %.2f MB | %s |\n", name, best, mb, mb <= 1.0 ? "yes" : "no");
    };
    vector<int> p(n, 0);
    for (int i = 1; i < n; ++i) p[i] = i - 1;
    row("one long chain", p);
    for (int i = 1; i < n; ++i) p[i] = (i - 1) / 2;
    row("complete binary tree", p);
    for (int i = 1; i < n; ++i) p[i] = 0;
    row("star", p);
    for (int i = 1; i < n; ++i) p[i] = (int)(rng() % i);
    row("random: any earlier town", p);
    for (int i = 1; i < n; ++i) p[i] = max(0, i - 1 - (int)(rng() % 3));
    row("random: one of the last 3 towns", p);
    for (int i = 1; i < n; ++i) p[i] = max(0, i - 1 - (int)(rng() % 100));
    row("random: one of the last 100 towns", p);
    for (int i = 1; i < n; ++i) p[i] = i < n / 2 ? i - 1 : (int)(rng() % i);
    row("a chain for half the towns, then random", p);
}
