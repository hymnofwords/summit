// Mend a word, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    // [region snippet]
    vector<vector<int>> fix(n, vector<int>(n, 0));
    for (int len = 2; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            fix[l][r] = s[l] == s[r] ? (len == 2 ? 0 : fix[l + 1][r - 1])
                                     : 1 + min(fix[l + 1][r], fix[l][r - 1]);
        }
    // [endregion]
    printf("%d\n", fix[0][n - 1]);
}
