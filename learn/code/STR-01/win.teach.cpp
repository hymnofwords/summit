// win: text s and pattern p (lowercase). Count the windows of s of length |p| that are anagrams of p.
#include <bits/stdc++.h>
using namespace std;
int main() {
    string s, p;
    cin >> s >> p;
    int n = s.size(), m = p.size(), found = 0;
    if (m <= n) {
        array<int, 26> need{}, have{};
        for (char c : p) ++need[c - 'a'];
        for (int i = 0; i < n; ++i) {
            ++have[s[i] - 'a'];
            if (i >= m) --have[s[i - m] - 'a'];
            if (i >= m - 1 && have == need) ++found;
        }
    }
    printf("%d\n", found);
}
