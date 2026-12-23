#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = 1 + rng() % 40;
    int kind = rng() % 4;   // 0: values 0..4 (many ties), 1: up to +-10^9, 2: sorted, 3: reverse sorted
    vector<long long> a(n);
    for (auto& v : a) v = kind == 0 ? (long long)(rng() % 5) : (long long)(rng() % 2000000001ULL) - 1000000000LL;
    if (kind == 2) sort(a.begin(), a.end());
    if (kind == 3) sort(a.rbegin(), a.rend());
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << a[i] << (i + 1 < n ? ' ' : '\n');
}
