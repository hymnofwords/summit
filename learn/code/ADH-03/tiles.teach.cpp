// tiles: n k, then a prefix (or - for none). Build a string of length n over the first k letters that starts with
// the prefix and has no two equal letters side by side and no letter equal to the one two places before.
// Print the smallest such string in dictionary order, or -1.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    char buf[300000];
    scanf("%d %d %s", &n, &k, buf);
    string s = (string(buf) == "-") ? "" : string(buf);
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] < 'a' || s[i] >= 'a' + k) { printf("-1\n"); return 0; }
        if (i >= 1 && s[i] == s[i - 1]) { printf("-1\n"); return 0; }
        if (i >= 2 && s[i] == s[i - 2]) { printf("-1\n"); return 0; }
    }
    while ((int)s.size() < n) {
        int sz = s.size();
        char pick = 0;
        for (int c = 0; c < k && !pick; ++c) {
            char ch = 'a' + c;
            if (sz >= 1 && s[sz - 1] == ch) continue;
            if (sz >= 2 && s[sz - 2] == ch) continue;
            pick = ch;
        }
        if (!pick) { printf("-1\n"); return 0; }
        s += pick;
    }
    printf("%s\n", s.c_str());
}
