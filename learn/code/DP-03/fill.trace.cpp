#include <bits/stdc++.h>
using namespace std;
// Mend the word "abcab": the table fix[l][r], filled by length, with the rule that fired.
int main() {
    string s = "abcab";
    int n = s.size();
    vector<vector<int>> fix(n, vector<int>(n, 0));
    printf("Word %s (positions 0 to %d). fix[l][r] = fewest insertions that make the piece l..r a palindrome.\n\n", s.c_str(), n - 1);
    printf("| length | piece | letters | ends | rule | fix |\n|:---:|:---:|:---:|:---:|:---|:---:|\n");
    for (int len = 1; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            const char* rule;
            if (len == 1) rule = "one letter: nothing to do";
            else if (s[l] == s[r]) { fix[l][r] = len == 2 ? 0 : fix[l + 1][r - 1]; rule = len == 2 ? "ends match, nothing inside" : "ends match: copy the inside"; }
            else { fix[l][r] = 1 + min(fix[l + 1][r], fix[l][r - 1]); rule = "ends differ: 1 + best of dropping one end"; }
            printf("| %d | %d..%d | %s | %c %c | %s | %d |\n", len, l, r, s.substr(l, len).c_str(), s[l], s[r], rule, fix[l][r]);
        }
    printf("\nThe whole word needs %d insertion(s).\n\nThe same numbers as a grid (row = l, column = r; blanks are pieces with l > r that are never needed):\n\n", fix[0][n - 1]);
    printf("| l \\ r |");
    for (int r = 0; r < n; ++r) printf(" %d |", r);
    printf("\n|:---|");
    for (int r = 0; r < n; ++r) printf(":---:|");
    printf("\n");
    for (int l = 0; l < n; ++l) {
        printf("| %d |", l);
        for (int r = 0; r < n; ++r) { if (r < l) printf("  |"); else printf(" %d |", fix[l][r]); }
        printf("\n");
    }
}
