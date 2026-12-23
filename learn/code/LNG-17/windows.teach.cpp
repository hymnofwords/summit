#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    multiset<int> w;
    for (int i = 0; i < n; ++i) {
        w.insert(a[i]);
        if (i >= k) w.erase(w.find(a[i - k]));      // one copy only
        if (i >= k - 1) cout << *w.rbegin() - *w.begin() << (i + 1 < n ? " " : "\n");
    }
}
