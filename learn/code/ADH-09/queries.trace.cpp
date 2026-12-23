#include <bits/stdc++.h>
using namespace std;

// Worst number of value questions over every peak position, for the three hill strategies.
int run(int n, int peak, int kind) {
    set<long long> asked;
    auto h = [&](long long i) -> long long {
        if (i > n) return -1000000000LL - i;
        asked.insert(i);
        return i <= peak ? 1000000 - (peak - i) : 1000000 - (i - peak);
    };
    int lo = 1, hi = n, found = 0;
    if (kind == 0) {
        while (hi - lo >= 3) { int m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3; if (h(m1) < h(m2)) lo = m1 + 1; else hi = m2 - 1; }
        found = lo;
        for (int i = lo + 1; i <= hi; ++i) if (h(i) > h(found)) found = i;
    } else if (kind == 1) {
        while (lo < hi) { int m = lo + (hi - lo) / 2; if (h(m) < h(m + 1)) lo = m + 1; else hi = m; }
        found = lo;
    } else {
        vector<long long> f{1, 2};
        while (f.back() < n + 1) f.push_back(f.end()[-1] + f.end()[-2]);
        long long a = 0;
        for (int k = f.size() - 1; k > 1; --k) { long long x = a + f[k] - f[k - 1], y = a + f[k - 1]; if (h(x) < h(y)) a = x; }
        found = a + 1;
    }
    if (found != peak) { printf("BUG %d %d %d\n", n, peak, kind); exit(1); }
    return asked.size();
}
int main() {
    printf("Worst number of questions over **every** peak position.\n\n| n | ternary | slope binary search | Fibonacci |\n|---:|---:|---:|---:|\n");
    for (int n : {10, 30, 100, 1000, 10000, 100000}) {
        int worst[3] = {0, 0, 0};
        int step = n > 1000 ? n / 997 + 1 : 1;
        for (int k = 0; k < 3; ++k) {
            for (int p = 1; p <= n; p += step) worst[k] = max(worst[k], run(n, p, k));
            worst[k] = max(worst[k], run(n, n, k));
        }
        printf("| %d | %d | %d | %d |\n", n, worst[0], worst[1], worst[2]);
    }
    printf("\nFor n above 1000 the peak positions were sampled about every n/1000 places, plus the last one.\n");
}
