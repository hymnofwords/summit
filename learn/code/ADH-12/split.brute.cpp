#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    int best = -1;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int in = 0, out = 0;
        for (int i = 0; i < n; ++i) (mask >> i & 1 ? in : out) += i + 1;
        if (in == out) {
            int k = __builtin_popcount(mask);
            if (best < 0 || k < best) best = k;
        }
    }
    cout << best << "\n";
}
