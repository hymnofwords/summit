#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, x;
    cin >> n >> x;
    bool found = false;
    for (int mask = 0; mask < (1 << 16) && !found; ++mask)     // subsets of 0..15
        if (__builtin_popcount(mask) == n) {
            int v = 0;
            for (int i = 0; i < 16; ++i)
                if (mask >> i & 1) v ^= i;
            found = v == x;
        }
    cout << (found ? "YES" : "NO") << "\n";
}
