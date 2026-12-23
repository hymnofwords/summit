#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; long long H;
    scanf("%d %lld", &n, &H);
    vector<long long> p(n);
    for (auto& v : p) scanf("%lld", &v);
    for (long long s = 1;; ++s) {                    // try every speed in order; the first that works is the smallest
        long long h = 0;
        for (long long v : p) h += (v + s - 1) / s;
        if (h <= H) { printf("%lld\n", s); return 0; }
    }
}
