// Brute force: try every way to place the brackets (plain recursion with no table).
#include <bits/stdc++.h>
using namespace std;
vector<long long> p;
long long go(int l, int r) {
    if (l == r) return 0;
    long long best = LLONG_MAX;
    for (int k = l; k < r; ++k) best = min(best, go(l, k) + go(k + 1, r) + p[l - 1] * p[k] * p[r]);
    return best;
}
int main() {
    int n;
    cin >> n;
    p.resize(n + 1);
    for (auto& x : p) cin >> x;
    cout << go(1, n) << "\n";
}
