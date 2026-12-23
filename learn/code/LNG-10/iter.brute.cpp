// Reference for iter.teach: index loops and hand-written shifting, no iterators or algorithms.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int q; cin >> q;
    vector<int> s;
    while (q--) {
        string c; cin >> c;
        if (c == "insert") { int p, x; cin >> p >> x; s.push_back(0); for (int i = (int)s.size() - 1; i > p; i--) s[i] = s[i - 1]; s[p] = x; }
        else if (c == "erase") { int p; cin >> p; for (int i = p; i + 1 < (int)s.size(); i++) s[i] = s[i + 1]; s.pop_back(); }
        else if (c == "reverse") { vector<int> t; for (int i = (int)s.size() - 1; i >= 0; i--) t.push_back(s[i]); s = t; }
        else if (c == "dedup") { set<int> st(s.begin(), s.end()); s.clear(); for (int x : st) s.push_back(x); }
        else if (c == "show" || c == "back") {
            if (s.empty()) { cout << "empty\n"; continue; }
            int n = s.size();
            for (int k = 0; k < n; k++) { int i = c == "show" ? k : n - 1 - k; cout << s[i] << (k + 1 < n ? " " : "\n"); }
        }
    }
}
