#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    cin >> q;
    vector<vector<int>> version(1);
    while (q--) {
        char op; int v, x;
        cin >> op >> v >> x;
        if (op == 'g') { cout << version[v][x] << '\n'; continue; }
        vector<int> next = version[v];
        next.insert(op == 'f' ? next.begin() : next.end(), x);
        version.push_back(next);
    }
}
