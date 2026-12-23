#include <bits/stdc++.h>
using namespace std;
vector<vector<int>> go(int n) {
    if (n == 1) return {{1}};
    vector<vector<int>> out;
    bool leftward = true;
    for (auto& q : go(n - 1)) {
        for (int i = 0; i < n; ++i) {
            int at = leftward ? n - 1 - i : i;
            auto p = q;
            p.insert(p.begin() + at, n);
            out.push_back(p);
        }
        leftward = !leftward;
    }
    return out;
}
int main() {
    int n;
    cin >> n;
    for (auto& p : go(n)) {
        for (int x : p) cout << x << " ";
        cout << "\n";
    }
}
