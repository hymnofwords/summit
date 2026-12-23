#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; string s;
    cin >> n >> s;
    if (s == "-") s = "";
    long long count = 0;
    for (long long mask = 0; mask < (1LL << (2 * n)); ++mask) {
        string t; int h = 0; bool ok = true;
        for (int i = 0; i < 2 * n; ++i) {
            t += (mask >> i & 1) ? '(' : ')';
            h += t.back() == '(' ? 1 : -1;
            if (h < 0) ok = false;
        }
        if (ok && h == 0 && t.compare(0, s.size(), s) == 0 && s.size() <= t.size()) ++count;
    }
    cout << count % 1000000007 << "\n";
}
