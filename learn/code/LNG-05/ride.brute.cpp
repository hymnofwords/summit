// LNG-05.06 Check: sorts the heights and measures distances.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, l; cin >> n >> l;
    vector<int> v(n);
    for (int& x : v) cin >> x;
    sort(v.begin(), v.end());
    auto lo = lower_bound(v.begin(), v.end(), l), hi = upper_bound(v.begin(), v.end(), l);
    cout << v.end() - lo << " " << hi - lo << "\n";
}
