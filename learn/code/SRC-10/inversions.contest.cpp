#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// pairs i < j with a[i] > a[j]; sorts a[lo, hi) on the way
ll countInversions(vector<int>& a, int lo, int hi) {
    if (hi - lo < 2) return 0;
    int mid = (lo + hi) / 2;
    ll total = countInversions(a, lo, mid) + countInversions(a, mid, hi);
    vector<int> merged;
    int i = lo, j = mid;
    while (i < mid || j < hi) {
        if (j == hi || (i < mid && a[i] <= a[j])) merged.push_back(a[i++]);
        else total += mid - i, merged.push_back(a[j++]);      // a[j] passes everything left in the first half
    }
    copy(merged.begin(), merged.end(), a.begin() + lo);
    return total;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << countInversions(a, 0, n) << "\n";
}
