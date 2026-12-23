// pal: a lowercase string. Print the fewest letter changes that make it a palindrome, then the
// lexicographically smallest palindrome reachable with that many changes.
#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    int changes = 0;
    for (int i = 0, j = (int)s.size() - 1; i < j; ++i, --j)
        if (s[i] != s[j]) {
            ++changes;
            s[i] = s[j] = min(s[i], s[j]);
        }
    printf("%d\n%s\n", changes, s.c_str());
}
