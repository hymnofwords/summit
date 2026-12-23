#include <bits/stdc++.h>
using namespace std;
// Hop lengths of "i += i & -i" for n = 10^6: the longest chain and the average over all starting points.
int main() {
    printf("| n | longest chain | average chain length | log2(n) rounded up |\n|---:|---:|---:|---:|\n");
    for (long long n : {1000LL, 100000LL, 1000000LL}) {
        long long longest = 0, sum = 0;
        for (long long i = 1; i <= n; ++i) {
            long long hops = 0;
            for (long long j = i; j <= n; j += j & -j) ++hops;
            longest = max(longest, hops); sum += hops;
        }
        printf("| %lld | %lld | %.2f | %d |\n", n, longest, (double)sum / n, 64 - __builtin_clzll(n - 1));
    }
}
