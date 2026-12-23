#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main() {
    string s;
    int q;
    cin >> s >> q;
    while (q--) {
        int i, j, h = 0;
        cin >> i >> j;
        while (i + h < (int)s.size() && j + h < (int)s.size() && s[i + h] == s[j + h]) ++h;
        cout << h << "\n";
    }
}
