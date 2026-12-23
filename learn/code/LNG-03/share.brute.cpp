// Check with whole numbers only: long division, digit by digit, 15 digits after the point.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        long long m, s; cin >> m >> s;
        long long top = 36 * m, bottom = 10 * s;   // 3.6 m / s = 36 m / (10 s)
        string out = to_string(top / bottom) + ".";
        long long rest = top % bottom;
        for (int i = 0; i < 15; i++) { rest *= 10; out += char('0' + rest / bottom); rest %= bottom; }
        cout << out << "\n";
    }
}
