#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    u64 n, c = 0;
    cin >> n;
    vector<u64> d;
    for (u64 i = 1; i * i <= n; ++i)
        if (n % i == 0) {
            d.push_back(i);
            if (i * i != n) d.push_back(n / i);
        }
    for (u64 x : d)
        for (u64 y : d)
            if (x <= y && lcm(x, y) == n) ++c;
    cout << c << "\n";
}
