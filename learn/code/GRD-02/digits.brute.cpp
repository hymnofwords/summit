#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    int k;
    cin >> s >> k;
    int n = (int)s.size();
    string best = "";
    bool have = false;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) != n - k) continue;
        string t;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) t += s[i];
        if (!have || t < best) { best = t; have = true; }
    }
    cout << best << "\n";
}
