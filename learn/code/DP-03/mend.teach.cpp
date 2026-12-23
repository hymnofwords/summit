// Mend a word, teaching version: the fewest letters to insert anywhere so that the word reads the same backwards.
// Input: one word of lower-case letters.
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
// [region solve]
// fix[l][r] = fewest insertions that make the piece s[l..r] a palindrome.
int mend(const string& s) {
    int n = s.size();
    vector<vector<int>> fix(n, vector<int>(n, 0));          // a piece of length 1 needs nothing
    for (int len = 2; len <= n; ++len) {                    // shortest pieces first
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            if (s[l] == s[r]) {
                fix[l][r] = (len == 2) ? 0 : fix[l + 1][r - 1];   // the two ends already match
            } else {
                fix[l][r] = 1 + min(fix[l + 1][r], fix[l][r - 1]); // add a mirror of one end
            }
        }
    }
    return fix[0][n - 1];
}
// [endregion]

int main() {
    string s;
    cin >> s;
    cout << mend(s) << "\n";
}
