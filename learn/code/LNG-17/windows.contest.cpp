#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    multiset<int> w(a.begin(), a.begin() + k);
    for (int i = k - 1; i < n; ++i) {
        if (i >= k) { w.erase(w.find(a[i - k])); w.insert(a[i]); }
        cout << *w.rbegin() - *w.begin() << (i + 1 < n ? " " : "\n");
    }
}
