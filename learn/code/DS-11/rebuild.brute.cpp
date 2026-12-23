#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    while (q--) {
        int type, x;
        long long y;
        cin >> type >> x >> y;
        if (type == 1) a[x - 1] += y;
        else cout << accumulate(a.begin() + x - 1, a.begin() + y, 0LL) << "\n";
    }
}
