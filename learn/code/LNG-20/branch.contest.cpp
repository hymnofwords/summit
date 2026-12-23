#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// adds the values that are at least t without a jump that depends on the data
long long sumAtLeast(const vector<long long>& a, long long t) {
    long long total = 0;
    for (long long x : a) total += x & -static_cast<long long>(x >= t);
    return total;
}
// [endregion]
int main() {
    int n;
    long long t;
    cin >> n >> t;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << sumAtLeast(a, t) << "\n";
}
