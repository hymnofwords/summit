// Random strictly increasing arrays (sometimes empty, sometimes with huge values) and targets
// that are present, between elements, below the first or above the last.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = rng() % 5 == 0 ? rng() % 3 : rng() % 40;
    long long step = rng() % 3 == 0 ? 1000000000000LL : 5;
    vector<long long> a; long long v = (long long)(rng() % 20) - 10;
    if (rng() % 4 == 0) v = -4000000000000000000LL;
    for (int i = 0; i < n; i++) { v += 1 + (long long)(rng() % step); a.push_back(v); }
    int q = 1 + rng() % 30;
    cout << n << "\n"; for (int i = 0; i < n; i++) cout << a[i] << (i + 1 < n ? ' ' : '\n'); if (n == 0) cout << "\n";
    cout << q << "\n";
    for (int k = 0; k < q; k++) {
        long long x;
        int r = rng() % 4;
        if (n > 0 && r < 2) x = a[rng() % n];
        else if (n > 0 && r == 2) x = a[rng() % n] + (rng() % 2 ? 1 : -1);
        else x = (long long)(rng() % 60) - 30;
        cout << x << "\n";
    }
}
