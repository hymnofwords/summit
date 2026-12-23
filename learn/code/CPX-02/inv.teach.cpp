// Input: n, then n numbers. Output: the number of pairs i < j with a[i] > a[j].
#include <bits/stdc++.h>
using namespace std;
// [region solve]
long long sortCount(vector<int>& a, int l, int r) {       // sorts a[l, r)
    if (r - l < 2) return 0;
    int m = (l + r) / 2;
    long long found = sortCount(a, l, m) + sortCount(a, m, r);
    vector<int> merged;
    int i = l, j = m;
    while (i < m || j < r) {
        if (j == r || (i < m && a[i] <= a[j])) merged.push_back(a[i++]);
        else found += m - i, merged.push_back(a[j++]);       // a[j] jumps over the rest of the left
    }
    copy(merged.begin(), merged.end(), a.begin() + l);
    return found;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    cout << sortCount(a, 0, n) << "\n";
}
