#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<ll> d(n + 1, 0);
    d[0] = 1;
    for (int part = 1; part <= n; ++part)
        for (int s = part; s <= n; ++s) d[s] = (d[s] + d[s - part]) % 1000000007;
    cout << d[n] << "\n";
}
