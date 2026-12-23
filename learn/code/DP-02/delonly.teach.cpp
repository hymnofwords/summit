// Matching words, teaching version: the fewest letters to delete (from both words together) so that the words become equal.
// Input: two lines, the words a and b. Output: the number of deletions.
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
// [region solve]
// lcs[i][j] = length of a longest common subsequence of the first i letters of a and the first j letters of b.
// Only the previous row is needed to fill the next one, so two rows are kept.
int commonLength(const string& a, const string& b) {
    vector<int> previous(b.size() + 1, 0), current(b.size() + 1, 0);
    for (size_t i = 1; i <= a.size(); ++i) {
        for (size_t j = 1; j <= b.size(); ++j) {
            if (a[i - 1] == b[j - 1]) current[j] = previous[j - 1] + 1;                // the last letters match: use them
            else current[j] = max(previous[j], current[j - 1]);                         // drop the last letter of a, or of b
        }
        swap(previous, current);
    }
    return previous[b.size()];
}
// [endregion]

int main() {
    string a, b;
    cin >> a >> b;
    cout << (int)(a.size() + b.size()) - 2 * commonLength(a, b) << "\n";
}
