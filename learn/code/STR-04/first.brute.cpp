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
        size_t at = text.find(p);
        cout << (at == string::npos ? -1 : (int)at + 1) << "\n";
    }
}
