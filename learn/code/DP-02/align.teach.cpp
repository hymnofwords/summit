// Matching DNA, teaching version: the best alignment score of two words. A matching pair scores +2, a mismatch -1, and a letter
// against a gap -2. Input: two lines, the words a and b. Output: the largest possible total score.
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
// [region solve]
// score[i][j] = best score for aligning the first i letters of a with the first j letters of b. Only the previous row is needed.
int bestScore(const string& a, const string& b) {
    const int MATCH = 2, MISMATCH = -1, GAP = -2;
    vector<int> previous(b.size() + 1), current(b.size() + 1);
    for (size_t j = 0; j <= b.size(); ++j) previous[j] = (int)j * GAP;           // b's letters all against gaps
    for (size_t i = 1; i <= a.size(); ++i) {
        current[0] = (int)i * GAP;                                                // a's letters all against gaps
        for (size_t j = 1; j <= b.size(); ++j) {
            int pair = previous[j - 1] + (a[i - 1] == b[j - 1] ? MATCH : MISMATCH);   // line the two letters up
            int gapInB = previous[j] + GAP;                                            // a's letter against a gap
            int gapInA = current[j - 1] + GAP;                                         // b's letter against a gap
            current[j] = max({pair, gapInB, gapInA});
        }
        swap(previous, current);
    }
    return previous[b.size()];
}
// [endregion]

int main() {
    string a, b;
    cin >> a >> b;
    cout << bestScore(a, b) << "\n";
}
