#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k, s;
    cin >> n >> k >> s;
    int best = -1;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) != k) continue;
        int sum = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) sum += i + 1;
        if (sum == s) best = max(best, mask);
    }
    if (best < 0) cout << "NO";
    else {
        cout << "YES";
        for (int i = n - 1; i >= 0; --i)
            if (best >> i & 1) cout << " " << i + 1;
    }
    cout << "\n";
}
