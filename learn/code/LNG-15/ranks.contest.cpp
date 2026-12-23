#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> v(n);
    for (int i = 0; i < n; ++i) { cin >> v[i].first; v[i].second = i; }
    sort(v.begin(), v.end());
    vector<int> r(n);
    int rank = 0;
    for (int i = 0; i < n; ++i) {
        if (i > 0 && v[i].first != v[i - 1].first) ++rank;
        r[v[i].second] = rank;
    }
    for (int x : r) cout << x << " ";
    cout << "\n";
}
