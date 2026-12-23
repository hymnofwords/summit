#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    u64 n, m, a, b, total = 0;
    cin >> n >> m >> a >> b;
    for (u64 i = 0; i < n; ++i) total += (a * i + b) / m;
    cout << total << "\n";
}
