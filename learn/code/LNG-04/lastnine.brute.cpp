// Check: the whole product, digit by digit, then its last nine digits.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    vector<long long> d{1};                 // lowest digit first
    while (n--) {
        long long x; cin >> x;
        long long carry = 0;
        for (auto& v : d) { long long c = v * x + carry; v = c % 10; carry = c / 10; }
        while (carry) { d.push_back(carry % 10); carry /= 10; }
    }
    long long out = 0;
    for (int i = min<int>(9, d.size()) - 1; i >= 0; i--) out = out * 10 + d[i];
    cout << out << "\n";
}
