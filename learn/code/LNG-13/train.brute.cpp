#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    cin >> q;
    vector<int> a;
    while (q--) {
        char op;
        int x, y;
        cin >> op >> x;
        if (op == 'D') { a.erase(find(a.begin(), a.end(), x)); continue; }
        cin >> y;
        a.insert(y == 0 ? a.begin() : find(a.begin(), a.end(), y) + 1, x);
    }
    if (a.empty()) cout << "EMPTY";
    for (size_t i = 0; i < a.size(); ++i) cout << (i ? " " : "") << a[i];
    cout << "\n";
}
