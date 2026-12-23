#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    int m;
    cin >> s >> m;
    vector<string> pats(m);
    for (auto& p : pats) cin >> p;
    for (auto& p : pats) {
        int c = 0;
        for (size_t i = 0; i + p.size() <= s.size(); ++i) c += s.substr(i, p.size()) == p;
        cout << c << "\n";
    }
}
