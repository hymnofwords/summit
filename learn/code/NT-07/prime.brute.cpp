#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    int q;
    cin >> q;
    while (q--) {
        u64 n;
        cin >> n;
        bool p = n >= 2;
        for (u64 d = 2; d <= n / d; ++d)
            if (n % d == 0) { p = false; break; }
        cout << (p ? "YES" : "NO") << "\n";
    }
}
