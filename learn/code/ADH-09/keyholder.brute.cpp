#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<string> k(n);
    for (auto& r : k) cin >> r;
    int ans = -1;
    for (int c = 0; c < n; ++c) {
        bool ok = true;
        for (int o = 0; o < n; ++o)
            if (o != c && (k[c][o] == '1' || k[o][c] == '0')) ok = false;
        if (ok) ans = c + 1;
    }
    cout << ans << "\n";
}
