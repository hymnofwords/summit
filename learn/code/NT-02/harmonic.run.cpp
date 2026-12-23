#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// The harmonic loop makes N/1 + N/2 + ... + N/N steps, close to N ln N; compare with the N * N pairs of "try every d for every m".
int main() {
    printf("| N | steps of the harmonic loop | N ln N | pairs (d, m) tried naively | the loop does this share |\n|---:|---:|---:|---:|---:|\n");
    for (int n : {1000, 10000, 100000, 1000000}) {
        ll steps = 0;
        for (int d = 1; d <= n; ++d) steps += n / d;
        double naive = (double)n * n;
        printf("| %d | %lld | %.0f | %.0f | %.3f%% |\n", n, steps, n * log((double)n), naive, 100.0 * steps / naive);
    }
}
