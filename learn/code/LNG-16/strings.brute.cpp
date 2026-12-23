#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    long long total = 1;
    for (int i = 0; i < n; ++i) total *= k;
    for (long long code = 0; code < total; ++code) {
        string s(n, 'a');
        long long c = code;
        for (int i = n - 1; i >= 0; --i) { s[i] = (char)('a' + c % k); c /= k; }
        bool ok = true;
        for (int i = 1; i < n; ++i) ok = ok && s[i] != s[i - 1];
        if (ok) cout << s << "\n";
    }
}
