#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = 1 + rng() % 20;
    long long cap = rng() % 2 ? 5 : 1000000000LL;
    vector<long long> len(n); long long total = 0;
    for (auto& v : len) { v = 1 + (long long)(rng() % cap); total += v; }
    int q = 1 + rng() % 20;
    cout << n << "\n"; for (int i = 0; i < n; i++) cout << len[i] << (i + 1 < n ? ' ' : '\n');
    cout << q << "\n";
    for (int k = 0; k < q; k++) { long long p = 1 + (long long)(rng() % total); if (rng() % 5 == 0) p = rng() % 2 ? 1 : total; cout << p << "\n"; }
}
