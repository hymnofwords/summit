#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string text;
    int m;
    cin >> text >> m;
    vector<string> pats(m);
    for (auto& p : pats) cin >> p;
    set<string> nodes = {""};
    for (auto& p : pats)
        for (int i = 1; i <= (int)p.size(); ++i) nodes.insert(p.substr(0, i));
    for (auto& p : pats) {
        int i = 1;
        while (!nodes.count(p.substr(i))) ++i;
        cout << p.size() - i << " ";
    }
    cout << "\n";
}
