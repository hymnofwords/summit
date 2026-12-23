#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main() {
    string s;
    cin >> s;
    int n = s.size();
    for (int p = 1; p <= n; ++p) {
        bool ok = true;
        for (int i = 0; i + p < n; ++i) ok &= s[i] == s[i + p];
        if (ok) cout << p << " ";
    }
    cout << "\n";
}
