#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    u64 a, b, m;
    cin >> a >> b >> m;
    u64 r = 0, x = a % m;
    for (int i = 63; i >= 0; --i) {
        r = (r >= m - r) ? r - (m - r) : r + r;
        if (b >> i & 1) r = (r >= m - x) ? r - (m - x) : r + x;
    }
    cout << r << " " << r << "\n";
}
