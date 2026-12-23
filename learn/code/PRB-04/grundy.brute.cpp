#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, e, k;
    cin >> n >> e >> k;
    vector<vector<int>> g(n);
    while (e--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
    vector<int> t(k);
    for (int& v : t) cin >> v;
    map<vector<int>, bool> memo;
    function<bool(vector<int>)> win = [&](vector<int> s) {
        sort(s.begin(), s.end());
        if (memo.count(s)) return memo[s];
        bool w = false;
        for (size_t i = 0; i < s.size() && !w; ++i)
            for (int to : g[s[i]]) {
                auto u = s;
                u[i] = to;
                if (!win(u)) { w = true; break; }
            }
        return memo[s] = w;
    };
    cout << (win(t) ? "First" : "Second") << "\n";
}
