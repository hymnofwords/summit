#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main() {
    string s;
    cin >> s;
    set<string> seen;
    ll total = 0;
    for (int l = 0; l < (int)s.size(); ++l)
        for (int r = l; r < (int)s.size(); ++r) {
            string w = s.substr(l, r - l + 1), v(w.rbegin(), w.rend());
            if (w == v) seen.insert(w), ++total;
        }
    cout << seen.size() << " " << total << "\n";
}
