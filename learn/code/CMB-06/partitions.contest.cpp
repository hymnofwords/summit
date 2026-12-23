#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// integer partitions of n, largest parts first, then set partitions of {0..m-1} as block labels
void integerParts(int left, int most, vector<int>& a, vector<vector<int>>& out) {
    if (left == 0) { out.push_back(a); return; }
    for (int x = min(left, most); x >= 1; --x) {                // parts never increase
        a.push_back(x);
        integerParts(left - x, x, a, out);
        a.pop_back();
    }
}
void setParts(int m, int used, vector<int>& a, vector<vector<int>>& out) {
    if ((int)a.size() == m) { out.push_back(a); return; }
    for (int b = 0; b <= used; ++b) {                           // an old block, or the next new one
        a.push_back(b);
        setParts(m, max(used, b + 1), a, out);
        a.pop_back();
    }
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> a;
    vector<vector<int>> p, q;
    integerParts(n, n, a, p);
    setParts(m, 0, a, q);
    cout << p.size() << "\n";
    for (auto& v : p) {
        for (int x : v) cout << x << " ";
        cout << "\n";
    }
    cout << q.size() << "\n";
    for (auto& v : q) {
        for (int x : v) cout << x << " ";
        cout << "\n";
    }
}
