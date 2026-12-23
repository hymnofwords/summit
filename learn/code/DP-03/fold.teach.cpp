// Thread folding, teaching version (the RNA-folding table with new names). A thread is a word over A, C, G, U. Letters at positions i < j
// may be tied together if they are A-U or C-G (either order) and j - i > gap. Ties may not share a letter and may not cross
// (no i < i2 < j < j2). Find the most ties.
// Input: gap, then the word.
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
// [region solve]
bool match(char x, char y) {
    return (x == 'A' && y == 'U') || (x == 'U' && y == 'A') || (x == 'C' && y == 'G') || (x == 'G' && y == 'C');
}

int fold(const string& s, int gap) {
    int n = s.size();
    // ties[l][r] = most ties using only letters l..r. Empty or tiny ranges hold 0.
    vector<vector<int>> ties(n + 1, vector<int>(n + 1, 0));
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            int best = ties[l + 1][r];                       // letter l stays free
            for (int k = l + gap + 1; k <= r; ++k) {         // letter l is tied to letter k
                if (!match(s[l], s[k])) continue;
                int inside = (k - 1 >= l + 1) ? ties[l + 1][k - 1] : 0;     // letters strictly between l and k
                int after = (k + 1 <= r) ? ties[k + 1][r] : 0;             // letters after k
                best = max(best, 1 + inside + after);
            }
            ties[l][r] = best;
        }
    }
    return n == 0 ? 0 : ties[0][n - 1];
}
// [endregion]

int main() {
    int gap;
    string s;
    cin >> gap >> s;
    cout << fold(s, gap) << "\n";
}
