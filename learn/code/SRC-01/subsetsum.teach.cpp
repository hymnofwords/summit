#include <bits/stdc++.h>
using namespace std;

// Count non-empty subsets of positions whose values add up to exactly S. Each subset is a bitmask.
int main() {
    int n;
    long long wanted;
    cin >> n >> wanted;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long count = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {         // mask 0 is the empty subset, which is skipped
        long long sum = 0;                                // up to 20 * 10^9: 64 bits
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) sum += a[i];
        if (sum == wanted) ++count;
    }
    cout << count << "\n";
}
