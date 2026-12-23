#include <bits/stdc++.h>
using namespace std;
int k; long long n;
vector<long long> lo;
long long rec(int i, long long left) {
    if (i == k - 1) return left >= lo[i];
    long long s = 0;
    for (long long x = lo[i]; x <= left; ++x) s += rec(i + 1, left - x);
    return s;
}
int main() {
    cin >> k >> n; lo.resize(k);
    for (auto& x : lo) cin >> x;
    cout << rec(0, n) % 1000000007 << "\n";
}
