// Snippets for DP-02 (Dynamic programming II: the classics). Every region is shown in an article; main() checks them with asserts.
#include <algorithm>
#include <bitset>
#include <cassert>
#include <cstdio>
#include <string>
#include <vector>
using namespace std;

// [region knap-row]
// 0/1 knapsack on one row: best[c] = largest value with total weight at most c. Capacity runs downwards,
// so best[c - w] still describes the situation *before* this item and the item is used at most once.
long long knapsack(int capacity, const vector<int>& weight, const vector<long long>& value) {
    vector<long long> best(capacity + 1, 0);
    for (size_t i = 0; i < weight.size(); ++i)
        for (int c = capacity; c >= weight[i]; --c)
            best[c] = max(best[c], best[c - weight[i]] + value[i]);
    return best[capacity];
}
// [endregion]

// [region knap-wrong]
// The same loop with the capacity running upwards: an item can now be used again and again (unbounded knapsack).
long long knapsackUpwards(int capacity, const vector<int>& weight, const vector<long long>& value) {
    vector<long long> best(capacity + 1, 0);
    for (size_t i = 0; i < weight.size(); ++i)
        for (int c = weight[i]; c <= capacity; ++c)
            best[c] = max(best[c], best[c - weight[i]] + value[i]);
    return best[capacity];
}
// [endregion]

// [region subset-bitset]
// Which sums can be made? One bit per sum; adding an item w shifts every reachable sum up by w.
const int MAXSUM = 2000;
bitset<MAXSUM + 1> reachableSums(const vector<int>& weight) {
    bitset<MAXSUM + 1> reach;
    reach[0] = 1;
    for (int w : weight) reach |= reach << w;
    return reach;
}
// [endregion]

// [region edit-distance]
// Fewest insertions, deletions and replacements turning a into b. dist[i][j] is the answer for the first i letters of a
// and the first j letters of b.
int editDistance(const string& a, const string& b) {
    vector<vector<int>> dist(a.size() + 1, vector<int>(b.size() + 1, 0));
    for (size_t i = 0; i <= a.size(); ++i) dist[i][0] = i;              // delete all i letters
    for (size_t j = 0; j <= b.size(); ++j) dist[0][j] = j;              // insert all j letters
    for (size_t i = 1; i <= a.size(); ++i)
        for (size_t j = 1; j <= b.size(); ++j)
            dist[i][j] = min({dist[i - 1][j] + 1,                                          // delete the last letter of a
                              dist[i][j - 1] + 1,                                          // insert the last letter of b
                              dist[i - 1][j - 1] + (a[i - 1] == b[j - 1] ? 0 : 1)});       // keep or replace
    return dist[a.size()][b.size()];
}
// [endregion]

// [region lcs-restore]
// A longest common subsequence itself, not only its length: fill the full table, then walk back from the corner.
string commonSubsequence(const string& a, const string& b) {
    vector<vector<int>> len(a.size() + 1, vector<int>(b.size() + 1, 0));
    for (size_t i = 1; i <= a.size(); ++i)
        for (size_t j = 1; j <= b.size(); ++j)
            len[i][j] = a[i - 1] == b[j - 1] ? len[i - 1][j - 1] + 1 : max(len[i - 1][j], len[i][j - 1]);
    string result;
    size_t i = a.size(), j = b.size();
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) result += a[i - 1], --i, --j;         // this letter is in the answer
        else if (len[i - 1][j] >= len[i][j - 1]) --i;                   // the better answer lies one row up
        else --j;                                                       // or one column left
    }
    return string(result.rbegin(), result.rend());
}
// [endregion]

// [region lis-restore]
// A longest strictly increasing subsequence itself in O(n log n): remember, for every position, the position before it.
vector<int> increasingSubsequence(const vector<int>& x) {
    vector<int> tailValue, tailIndex, before(x.size(), -1);
    for (size_t i = 0; i < x.size(); ++i) {
        size_t k = lower_bound(tailValue.begin(), tailValue.end(), x[i]) - tailValue.begin();
        if (k == tailValue.size()) tailValue.push_back(x[i]), tailIndex.push_back(i);
        else tailValue[k] = x[i], tailIndex[k] = i;
        before[i] = k ? tailIndex[k - 1] : -1;                          // the subsequence of length k ends just before i
    }
    vector<int> result;
    for (int i = tailIndex.empty() ? -1 : tailIndex.back(); i >= 0; i = before[i]) result.push_back(x[i]);
    reverse(result.begin(), result.end());
    return result;
}
// [endregion]

// [region hirschberg]
// Last row of the LCS table of a and b, using two rows.
vector<int> lastRow(const string& a, const string& b) {
    vector<int> prev(b.size() + 1, 0), cur(b.size() + 1, 0);
    for (char c : a) {
        for (size_t j = 1; j <= b.size(); ++j) cur[j] = c == b[j - 1] ? prev[j - 1] + 1 : max(prev[j], cur[j - 1]);
        swap(prev, cur);
    }
    return prev;
}
// A longest common subsequence in linear memory: split a in the middle, find the best place to cut b, and solve both halves.
string commonSubsequenceLinear(const string& a, const string& b) {
    if (a.empty() || b.empty()) return "";
    if (a.size() == 1) return b.find(a[0]) == string::npos ? "" : a;
    size_t mid = a.size() / 2;
    vector<int> left = lastRow(a.substr(0, mid), b);                    // prefix of a against every prefix of b
    string aTail(a.rbegin(), a.rbegin() + (a.size() - mid)), bRev(b.rbegin(), b.rend());
    vector<int> right = lastRow(aTail, bRev);                           // suffix of a against every suffix of b
    size_t cut = 0;
    int best = -1;
    for (size_t j = 0; j <= b.size(); ++j)
        if (left[j] + right[b.size() - j] > best) best = left[j] + right[b.size() - j], cut = j;
    return commonSubsequenceLinear(a.substr(0, mid), b.substr(0, cut)) + commonSubsequenceLinear(a.substr(mid), b.substr(cut));
}
// [endregion]

int main() {
    assert(knapsack(10, {5, 4, 6, 3}, {10, 40, 30, 50}) == 90);
    assert(knapsack(7, {3, 4, 5}, {4, 5, 6}) == 9);
    assert(knapsackUpwards(7, {3, 4, 5}, {4, 5, 6}) == 9);
    assert(knapsack(6, {3, 5}, {4, 7}) == 7 && knapsackUpwards(6, {3, 5}, {4, 7}) == 8);   // the wrong loop uses the weight-3 item twice
    auto reach = reachableSums({1, 3, 3, 5});
    for (int s = 0; s <= 12; ++s) assert(reach[s] == (s != 2 && s != 10));
    assert(editDistance("LOVE", "MOVIE") == 2);
    assert(editDistance("", "abc") == 3 && editDistance("kitten", "sitting") == 3);
    assert(commonSubsequence("AGGTAB", "GXTXAYB").size() == 4);
    assert(commonSubsequenceLinear("AGGTAB", "GXTXAYB").size() == 4);
    for (const char* x : {"abcbdab", "bdcaba"}) (void)x;
    string p = commonSubsequenceLinear("abcbdab", "bdcaba");
    assert(p.size() == 4);
    vector<int> lis = increasingSubsequence({6, 2, 5, 1, 7, 4, 8, 3});
    assert(lis.size() == 4);
    for (size_t i = 1; i < lis.size(); ++i) assert(lis[i - 1] < lis[i]);
    puts("snippets ok");
}
