#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n), goal(n);
    for (int& x : a) cin >> x;
    iota(goal.begin(), goal.end(), 1);
    map<vector<int>, int> d{{a, 0}};
    queue<vector<int>> q;
    q.push(a);
    while (!q.empty()) {
        auto v = q.front();
        q.pop();
        if (v == goal) {
            cout << d[v] << "\n";
            return 0;
        }
        for (int k = 2; k <= n; ++k) {
            auto w = v;
            reverse(w.begin(), w.begin() + k);
            if (!d.count(w)) d[w] = d[v] + 1, q.push(w);
        }
    }
}
