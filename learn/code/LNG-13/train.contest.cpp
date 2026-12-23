#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    cin >> q;
    list<int> train;
    vector<list<int>::iterator> where(1001);
    while (q--) {
        char op;
        int x, y;
        cin >> op >> x;
        if (op == 'D') { train.erase(where[x]); continue; }
        cin >> y;
        where[x] = train.insert(y == 0 ? train.begin() : next(where[y]), x);
    }
    if (train.empty()) cout << "EMPTY";
    for (auto it = train.begin(); it != train.end(); ++it) cout << (it == train.begin() ? "" : " ") << *it;
    cout << "\n";
}
