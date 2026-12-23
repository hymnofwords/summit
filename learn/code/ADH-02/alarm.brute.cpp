#include <bits/stdc++.h>
using namespace std;
// Looks at every window and every start position instead of keeping a counter.
int main() {
    int n, k, t;
    cin >> n >> k >> t;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    int first = -1;
    for (int end = k; end <= n && first == -1; ++end) {
        bool all = true;
        for (int i = end - k; i < end; ++i) if (a[i] <= t) all = false;
        if (all) first = end;
    }
    int longest = 0, runs = 0;
    for (int s = 0; s < n; ++s) {
        if (a[s] > t && (s == 0 || a[s - 1] <= t)) {
            ++runs;
            int e = s;
            while (e < n && a[e] > t) ++e;
            longest = max(longest, e - s);
        }
    }
    cout << first << " " << longest << " " << runs << "\n";
}
