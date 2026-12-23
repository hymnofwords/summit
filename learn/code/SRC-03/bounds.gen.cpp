#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = rng() % 6 == 0 ? rng() % 2 : rng() % 30;
    int spread = 1 + rng() % 12;
    vector<long long> a(n);
    for (auto& v : a) v = (long long)(rng() % spread) - spread / 2;
    sort(a.begin(), a.end());
    int q = 1 + rng() % 25;
    cout << n << "\n"; for (int i = 0; i < n; i++) cout << a[i] << (i + 1 < n ? ' ' : '\n'); if (n == 0) cout << "\n";
    cout << q << "\n";
    for (int k = 0; k < q; k++) cout << (long long)(rng() % (spread + 6)) - spread / 2 - 3 << "\n";
}
