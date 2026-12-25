#include <bits/stdc++.h>
using namespace std;

int main() {
    int bits, q;
    cin >> bits >> q;
    set<int> s;
    while (q--) {
        char op; int x;
        cin >> op >> x;
        if (op == '+') s.insert(x);
        else if (op == '-') s.erase(x);
        else if (op == '?') cout << s.count(x) << '\n';
        else {
            auto it = s.upper_bound(x);
            cout << (it == s.end() ? -1 : *it) << '\n';
        }
    }
}
