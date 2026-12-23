#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    int q;
    cin >> s >> q;
    while (q--) {
        string p;
        cin >> p;
        int c = 0;
        for (size_t i = 0; i + p.size() <= s.size(); ++i) c += s.substr(i, p.size()) == p;
        cout << c << "\n";
    }
}
