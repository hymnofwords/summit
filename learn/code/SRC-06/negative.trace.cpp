#include <bits/stdc++.h>
using namespace std;
// Find the smallest array (values -2..3, length up to 5) where the "shrink while enough" sweep misses the shortest
// segment with sum >= 3, which happens once negative numbers are allowed.
int shortestSweep(const vector<int>& a, int S) {
    int n = (int)a.size(), best = n + 1, l = 0, sum = 0;
    for (int r = 0; r < n; ++r) {
        sum += a[r];
        while (l <= r && sum >= S) { best = min(best, r - l + 1); sum -= a[l++]; }
    }
    return best;
}
int shortestBrute(const vector<int>& a, int S) {
    int n = (int)a.size(), best = n + 1;
    for (int l = 0; l < n; ++l) { int s = 0; for (int r = l; r < n; ++r) { s += a[r]; if (s >= S) { best = min(best, r - l + 1); break; } } }
    return best;
}
int main() {
    int S = 3;
    for (int len = 1; len <= 5; ++len) {
        vector<int> a(len, -2);
        while (true) {
            if (shortestSweep(a, S) != shortestBrute(a, S)) {
                cout << "Array:";
                for (int v : a) cout << ' ' << v;
                cout << "\n\nTarget: a sum of at least " << S << ".\n\n";
                int sw = shortestSweep(a, S);
                cout << "- the sweep reports " << (sw == len + 1 ? string("no such segment") : "a shortest length of " + to_string(sw)) << "\n";
                cout << "- checking every segment gives " << shortestBrute(a, S) << "\n";
                return 0;
            }
            int i = len - 1;
            while (i >= 0 && a[i] == 3) { a[i] = -2; --i; }
            if (i < 0) break;
            ++a[i];
        }
    }
}
