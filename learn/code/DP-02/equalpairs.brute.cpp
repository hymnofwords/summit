// Brute force: every string.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    cin >> n >> k;
    long long count = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int equal = 0;
        for (int i = 0; i + 1 < n; ++i)
            if ((mask >> i & 1) == (mask >> (i + 1) & 1)) ++equal;
        if (equal == k) ++count;
    }
    cout << count % 998244353 << "\n";
}
