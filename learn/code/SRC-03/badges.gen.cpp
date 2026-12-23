#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = rng() % 30, q = 1 + rng() % 30;
    long long range = rng() % 2 ? 40 : 1000000000000000000LL;
    vector<long long> b(n);
    for (auto& x : b) x = (long long)(rng() % range);
    cout << n << " " << q << "\n";
    for (int i = 0; i < n; i++) cout << b[i] << (i + 1 < n ? ' ' : '\n');
    if (n == 0) cout << "\n";
    for (int k = 0; k < q; k++) cout << ((n > 0 && rng() % 2) ? b[rng() % n] : (long long)(rng() % range)) << "\n";
}
