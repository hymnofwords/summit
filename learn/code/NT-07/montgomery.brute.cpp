#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    int n;
    u64 m;
    cin >> n >> m;
    u64 r = 1 % m, x;
    while (n--) cin >> x, r = (u128)r * (x % m) % m;
    cout << r << "\n";
}
