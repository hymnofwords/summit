#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    set<int> s;
    for (int i = 0; i < n; ++i) { int x; cin >> x; s.insert(x); }
    while (q--) {
        int x;
        cin >> x;
        auto it = s.lower_bound(x);                 // first element that is >= x
        if (it == s.end()) cout << -1 << "\n";
        else cout << *it << "\n";
    }
}
