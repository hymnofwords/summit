#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> a(n), b(m);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    for (int i = 0; i < max(n, m); ++i) {
        bool haveA = i < n, haveB = i < m;
        if (haveA != haveB || (haveA && a[i] != b[i])) { cout << i + 1 << "\n"; return 0; }
    }
    cout << 0 << "\n";
}
