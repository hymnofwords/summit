#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    int n;
    cin >> n;
    ll c = 0, t = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) {
            int g = __gcd(i, j);
            c += g == 1, t += g;
        }
    cout << c << " " << t << "\n";
}
