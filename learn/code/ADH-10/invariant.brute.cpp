#include <bits/stdc++.h>
using namespace std;
using ll = long long;
set<vector<int>> seen;
int best = INT_MAX;
void go(vector<int> v) {
    sort(v.begin(), v.end());
    if (!seen.insert(v).second) return;
    if (v.size() == 1) { best = min(best, v[0]); return; }
    for (int i = 0; i < (int)v.size(); ++i)
        for (int j = i + 1; j < (int)v.size(); ++j) {
            vector<int> u;
            for (int k = 0; k < (int)v.size(); ++k)
                if (k != i && k != j) u.push_back(v[k]);
            u.push_back(abs(v[i] - v[j]));
            go(u);
        }
}
int main() {
    int n;
    cin >> n;
    vector<int> v(n);
    iota(v.begin(), v.end(), 1);
    go(v);
    cout << best << "\n";
}
