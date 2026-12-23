// LNG-04.07 Check: the product on paper as digits, then the rest digit by digit.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        string a, b; unsigned long long m; cin >> a >> b >> m;
        int p = a.size(), q = b.size();
        vector<int> d(p + q, 0);
        for (int i = 0; i < p; i++) for (int j = 0; j < q; j++) d[i + j] += (a[p - 1 - i] - '0') * (b[q - 1 - j] - '0');
        for (int i = 0; i + 1 < p + q; i++) { d[i + 1] += d[i] / 10; d[i] %= 10; }
        unsigned long long r = 0;                       // r < m <= 10^18, so 10 r + 9 fits into unsigned long long
        for (int i = p + q - 1; i >= 0; i--) r = (r * 10 + (unsigned long long)d[i]) % m;
        cout << r << "\n";
    }
}
