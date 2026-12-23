#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    int k;
    cin >> s >> k;
    string best;
    for (int mask = 0; mask < (1 << s.size()); ++mask) {
        if (__builtin_popcount(mask) != k) continue;
        string t;
        for (size_t i = 0; i < s.size(); ++i)
            if (mask >> i & 1) t += s[i];
        if (best.empty() || t < best) best = t;
    }
    cout << best << "\n";
}
