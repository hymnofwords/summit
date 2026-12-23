#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    long long n, d; cin >> n >> d;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    sort(a.begin(), a.end());
    long long pairs = 0;
    for (long long i = 0; i < n; ++i)
        pairs += upper_bound(a.begin() + i + 1, a.end(), a[i] + d) - (a.begin() + i + 1);   // how many later numbers are at most a[i] + d
    cout << pairs << "\n";
}
