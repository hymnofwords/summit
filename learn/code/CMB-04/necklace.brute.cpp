#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    cin >> n >> k;
    set<string> seen;
    long long total = 1;
    for (int i = 0; i < n; ++i) total *= k;
    for (long long code = 0; code < total; ++code) {
        long long x = code;
        string s(n, 'a'), best;
        for (char& c : s) c = 'a' + x % k, x /= k;
        best = s;
        for (int r = 1; r < n; ++r) best = min(best, s.substr(r) + s.substr(0, r));
        seen.insert(best);
    }
    cout << seen.size() % 1000000007 << "\n";
}
