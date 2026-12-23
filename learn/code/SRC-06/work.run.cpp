#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// How much work does counting small products take? A naive count looks at every segment; the sweep counts its own pointer steps.
int main() {
    mt19937_64 rng(5);
    printf("| n | segments the naive method looks at | pointer steps of the sweep (measured) | answer (good segments) |\n|---:|---:|---:|---:|\n");
    for (int n : {1000, 10000, 100000}) {
        vector<ll> a(n);
        for (ll& v : a) v = 1 + rng() % 4;
        ll K = 1000, sweepSteps = 0, product = 1, count = 0;
        int l = 0;
        for (int r = 0; r < n; ++r) {
            product *= a[r]; ++sweepSteps;
            while (l <= r && product >= K) { product /= a[l++]; ++sweepSteps; }
            count += r - l + 1;
        }
        printf("| %d | %lld | %lld | %lld |\n", n, (ll)n * (n + 1) / 2, sweepSteps, count);
    }
}
