#include <bits/stdc++.h>
using namespace std;
int main() {
    string s, p;
    cin >> s >> p;
    int n = s.size(), m = p.size();
    if (m > n) { puts("0"); return 0; }
    vector<int> diff(26, 0);                       // diff = (window count) - (pattern count)
    for (char c : p) --diff[c - 'a'];
    int nonzero = 0;                               // how many cells differ from zero
    auto add = [&](int cell, int delta) {
        if (diff[cell] != 0) --nonzero;
        diff[cell] += delta;
        if (diff[cell] != 0) ++nonzero;
    };
    for (int i = 0; i < 26; ++i) if (diff[i]) ++nonzero;
    int found = 0;
    for (int i = 0; i < n; ++i) {
        add(s[i] - 'a', +1);
        if (i >= m) add(s[i - m] - 'a', -1);
        if (i >= m - 1 && nonzero == 0) ++found;
    }
    printf("%d\n", found);
}
