#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> v(n);
    for (auto& x : v) cin >> x;
    int q;
    cin >> q;
    while (q--) {
        int i;
        cin >> i;
        // [region snippet]
        // Check first, then index: the contest habit. Cheaper than at() + catch, and the
        // rule "0 <= i < size" is written where you can see it.
        if (i < 0 || i >= (int)v.size()) cout << "index " << i << " is outside 0.." << n - 1 << '\n';
        else cout << v[i] << '\n';
        // [endregion]
    }
}
