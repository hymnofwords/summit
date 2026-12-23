// Random input for tasks.*: small n, many ties, sometimes sorted, sometimes all negative.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto pick = [&](long long lo, long long hi) { return lo + (long long)(rng() % (unsigned long long)(hi - lo + 1)); };
    int n = (int)pick(1, 30);
    int mode = (int)pick(0, 4);
    long long lim = mode == 4 ? 1'000'000'000LL : 6;
    vector<long long> a(n);
    for (auto& x : a) x = mode == 3 ? pick(-lim, -1) : pick(-lim, lim);
    if (mode == 2) sort(a.begin(), a.end());
    long long g = pick(-lim, lim);
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << a[i] << (i + 1 < n ? ' ' : '\n');
    cout << g << "\n";
}
