#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string text;
    int m;
    cin >> text >> m;
    vector<string> pats(m);
    for (auto& p : pats) cin >> p;
    for (auto& p : pats) {
        int c = 0;
        for (size_t i = 0; i + p.size() <= text.size(); ++i) c += text.substr(i, p.size()) == p;
        cout << c << "\n";
    }
}
