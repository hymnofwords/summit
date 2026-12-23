#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ll N, total = 0;
    int m;
    cin >> N >> m;
    for (ll x = 0; x <= N; ++x) {
        string s = to_string(x);
        int sum = 0;
        bool ok = true;
        for (int i = 0; i < (int)s.size(); ++i) {
            sum += s[i] - '0';
            if (i && s[i] == s[i - 1]) ok = false;
        }
        total += ok && sum % m == 0;
    }
    cout << total << "\n";
}
