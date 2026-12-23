#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = rng() % 25;
    long long cap = rng() % 2 ? 10 : 1000000000LL;
    vector<long long> a(n);
    for (auto& v : a) v = 1 + (long long)(rng() % cap);
    long long s = (long long)(rng() % (2 * cap + 2));
    cout << n << ' ' << s << "\n";
    for (int i = 0; i < n; i++) cout << a[i] << (i + 1 < n ? " " : "");
    cout << "\n";
}
