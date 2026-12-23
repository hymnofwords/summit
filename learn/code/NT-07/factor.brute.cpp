#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    u64 n;
    cin >> n;
    vector<u64> p;
    for (u64 d = 2; d <= n / d; ++d)
        while (n % d == 0) p.push_back(d), n /= d;
    if (n > 1) p.push_back(n);
    cout << p.size() << "\n";
    for (u64 x : p) cout << x << " ";
    cout << "\n";
}
