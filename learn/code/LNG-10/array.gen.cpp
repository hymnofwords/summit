// Random input for array.*: n in [1, 100], values in [-10^9, 10^9], with small values often.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto pick = [&](long long lo, long long hi) { return lo + (long long)(rng() % (unsigned long long)(hi - lo + 1)); };
    int n = (int)pick(1, 100);
    long long lim = pick(0, 2) == 0 ? 1'000'000'000LL : 20;
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << pick(-lim, lim) << (i + 1 < n ? ' ' : '\n');
}
