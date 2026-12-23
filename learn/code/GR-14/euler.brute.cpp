#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& x : e) cin >> x.first >> x.second;
    sort(e.begin(), e.end());
    vector<int> used(m, 0), path{0};
    function<bool(int, int)> go = [&](int v, int count) {
        if (count == m) return v == 0;
        for (int i = 0; i < m; ++i)
            if (!used[i] && e[i].first == v) {
                used[i] = 1;
                path.push_back(e[i].second);
                if (go(e[i].second, count + 1)) return true;
                path.pop_back();
                used[i] = 0;
            }
        return false;
    };
    if (!go(0, 0)) cout << "NO";
    else for (int v : path) cout << v << " ";
    cout << "\n";
}
