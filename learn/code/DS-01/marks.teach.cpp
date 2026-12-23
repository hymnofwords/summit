// marks: n values in 0..10^6. Print: the most common value (smallest on a tie), its count,
// the smallest value from 0 up that never appears, and how many values appear exactly once.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> cnt(1000002, 0);
    for (int i = 0; i < n; ++i) { int v; scanf("%d", &v); ++cnt[v]; }
    int mode = 0, modeCount = 0, mex = -1, once = 0;
    for (int v = 0; v <= 1000001; ++v) {
        if (cnt[v] > modeCount) { modeCount = cnt[v]; mode = v; }
        if (cnt[v] == 0 && mex == -1) mex = v;
        if (cnt[v] == 1) ++once;
    }
    printf("%d %d %d %d\n", mode, modeCount, mex, once);
}
