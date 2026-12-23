#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    while (q--) {
        int l, r;
        cin >> l >> r;
        map<int, long long> c;
        for (int i = l - 1; i < r; ++i) c[a[i]]++;
        long long result = 0;
        for (auto& entry : c) { [[maybe_unused]] long long v = entry.first, k = entry.second; result += k * (k - 1) / 2; }
        cout << result << "\n";
    }
}
