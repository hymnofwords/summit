#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    int best = 1;
    for (int mask = 1; mask < (1 << n); ++mask) {
        vector<long long> keep;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) keep.push_back(a[i]);
        bool ok = true;
        for (size_t i = 1; i < keep.size() && ok; ++i) {
            if (keep[i] == keep[i - 1]) ok = false;
            if (i >= 2 && ((keep[i] > keep[i - 1]) == (keep[i - 1] > keep[i - 2]))) ok = false;
        }
        if (ok) best = max(best, (int)keep.size());
    }
    printf("%d\n", best);
}
