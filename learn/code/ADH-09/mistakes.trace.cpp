#include <bits/stdc++.h>
using namespace std;

int main() {
    printf("### Stepping by a fixed 10 with two phones\n\n");
    int worst = 0, where = 0;
    for (int p = 1; p <= 101; ++p) {
        int d = 0, last = 0, first = 101;
        for (int f = 10; f <= 100; f += 10) { ++d; if (f >= p) { first = f; break; } last = f; }
        for (int f = last + 1; f < first; ++f) { ++d; if (f >= p) break; }
        if (d > worst) { worst = d; where = p; }
    }
    printf("Worst case on 100 floors: %d drops, when the first breaking floor is %d.\n\n", worst, where);

    printf("### Halving with only two phones\n\n");
    worst = 0;
    for (int p = 1; p <= 101; ++p) {
        int lo = 1, hi = 101, phones = 2, d = 0;
        while (lo < hi && phones > 1) { int m = (lo + hi) / 2; ++d; if (m >= p) { hi = m; --phones; } else lo = m + 1; }
        for (int f = lo; f < hi; ++f) { ++d; if (f >= p) break; }
        if (d > worst) { worst = d; where = p; }
    }
    printf("Halve while two phones remain, then walk: worst %d drops on 100 floors, when the first breaking floor is %d.\n\n", worst, where);

    printf("### Ternary search on a plateau\n\n");
    vector<int> h{1, 2, 2, 2, 2, 2, 2, 3, 1};
    int lo = 1, hi = 9;
    while (hi - lo >= 3) {
        int m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        printf("heights `1 2 2 2 2 2 2 3 1`: probes %d and %d read %d and %d; ", m1, m2, h[m1 - 1], h[m2 - 1]);
        if (h[m1 - 1] < h[m2 - 1]) lo = m1 + 1; else hi = m2 - 1;
        printf("keep %d..%d\n\n", lo, hi);
    }
    int best = lo;
    for (int i = lo + 1; i <= hi; ++i) if (h[i - 1] > h[best - 1]) best = i;
    printf("The program answers place %d (height %d). The true peak is place 8 (height 3).\n\n", best, h[best - 1]);

    printf("### A loop that never ends\n\n");
    lo = 1; hi = 3;
    printf("`while (hi - lo >= 2)` with `lo = m1; hi = m2;` on 1..3: ");
    for (int it = 0; it < 4; ++it) {
        int m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        printf("(%d, %d, probes %d %d) ", lo, hi, m1, m2);
        if (it % 2 == 0) lo = m1; else hi = m2;
    }
    printf("and so on for ever.\n\n");

    printf("### Asking the right half too\n\n");
    string s = "0010000000000110";
    int calls = 0;
    function<void(int, int)> go = [&](int l, int r) {
        ++calls;
        int c = count(s.begin() + l, s.begin() + r + 1, '1');
        if (c == 0 || c == r - l + 1) return;
        int m = (l + r) / 2;
        go(l, m); go(m + 1, r);
    };
    go(0, 15);
    printf("Asking both halves every time uses %d questions on the 16-lamp row; deriving the right half uses 8. The limit is 13.\n\n", calls);

    printf("### Skipping the check of the candidate\n\n");
    printf("Two people, nobody knows anybody: elimination keeps person 1, who is not a keyholder, because person 2 does not know person 1.\n");
}
