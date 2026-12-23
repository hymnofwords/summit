// Brute force: try every subsequence of a and test whether it is a subsequence of b.
#include <bits/stdc++.h>
using namespace std;
int main() {
    string a, b;
    cin >> a >> b;
    int n = a.size(), best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        string s;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) s += a[i];
        size_t pos = 0;
        for (char c : b)
            if (pos < s.size() && s[pos] == c) ++pos;
        if (pos == s.size()) best = max(best, (int)s.size());
    }
    cout << (int)(a.size() + b.size()) - 2 * best << "\n";
}
