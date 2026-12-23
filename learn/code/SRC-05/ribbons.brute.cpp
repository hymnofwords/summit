#include <bits/stdc++.h>
using namespace std;
// The best length is always a ribbon cut into c equal pieces: L = r_i / c. Lengths are in hundredths, so the check is exact.
int main() {
    int n; long long M;
    scanf("%d %lld", &n, &M);
    vector<long long> r(n);
    for (auto& v : r) { double x; scanf("%lf", &x); v = llround(x * 100); }
    long double best = 0;
    for (int i = 0; i < n; ++i)
        for (long long c = 1; c <= M; ++c) {         // candidate L = r[i] / c  (in hundredths)
            long long pieces = 0;
            for (int j = 0; j < n; ++j) pieces += r[j] * c / r[i];     // floor(r[j] / (r[i] / c))
            if (pieces >= M) best = max(best, (long double)r[i] / c);
        }
    printf("%.9Lf\n", best / 100);
}
