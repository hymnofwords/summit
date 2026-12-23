#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    cin >> s;
    for (int len = (int)s.size() - 1; len > 0; --len) {
        map<string, int> c;
        for (int i = 0; i + len <= (int)s.size(); ++i) ++c[s.substr(i, len)];
        for (auto& [w, k] : c)
            if (k > 1) { cout << w << "\n"; return 0; }
    }
    cout << "-\n";
}
