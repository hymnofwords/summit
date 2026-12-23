// Reference for growvec: the same commands on std::vector.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    cin >> q;
    vector<int> v;
    while (q--) {
        string c;
        cin >> c;
        if (c == "push") { int x; cin >> x; v.push_back(x); }
        else if (c == "pop") v.pop_back();
        else if (c == "back") cout << v.back() << "\n";
        else if (c == "size") cout << v.size() << "\n";
        else if (c == "get") { int i; cin >> i; cout << v.at(i) << "\n"; }
        else if (c == "set") { int i, x; cin >> i >> x; v.at(i) = x; }
    }
}
