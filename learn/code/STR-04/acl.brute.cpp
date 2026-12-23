#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    for (int i = 0; i < n; ++i) {
        int h = 0;
        while (i + h < n && a[h] == a[i + h]) ++h;
        cout << h << " ";
    }
    cout << "\n";
    vector<pair<vector<int>, int>> v;
    for (int i = 0; i < n; ++i) v.push_back({vector<int>(a.begin() + i, a.end()), i});
    sort(v.begin(), v.end());
    for (auto& p : v) cout << p.second << " ";
    cout << "\n";
}
