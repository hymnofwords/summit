#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    cin >> s;
    s += "$";
    map<string, set<char>> after;
    set<string> all;
    for (int i = 0; i < (int)s.size(); ++i)
        for (int len = 1; i + len <= (int)s.size(); ++len) {
            all.insert(s.substr(i, len));
            if (i + len < (int)s.size()) after[s.substr(i, len)].insert(s[i + len]);
        }
    ll nodes = 1 + s.size();
    for (auto& [w, c] : after) nodes += c.size() > 1;
    cout << nodes << " " << all.size() << "\n";
}
