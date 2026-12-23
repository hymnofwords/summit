#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main() {
    string s;
    cin >> s;
    set<string> seen;
    for (int r = 1; r <= (int)s.size(); ++r) {
        for (int l = 0; l < r; ++l) seen.insert(s.substr(l, r - l));
        cout << seen.size() << " ";
    }
    cout << "\n";
}
