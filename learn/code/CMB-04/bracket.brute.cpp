#include <bits/stdc++.h>
using namespace std;
int main() {
    int len;
    string p;
    cin >> len >> p;
    if (p == "-") p = "";
    int m = len - (int)p.size();
    long long count = 0;
    for (int mask = 0; m >= 0 && mask < (1 << m); ++mask) {
        string s = p;
        for (int i = 0; i < m; ++i) s += (mask >> i & 1) ? '(' : ')';
        int bal = 0;
        bool ok = true;
        for (char ch : s) ok &= (bal += ch == '(' ? 1 : -1) >= 0;
        count += ok && bal == 0;
    }
    cout << count << "\n";
}
