// Ways to cut a text into words, teaching version.
// Input: the text (lower-case letters), m, then m different words, one per line.
// Output: in how many ways the text can be written as a sequence of dictionary words (words may be reused),
// modulo 1000000007.
#include <iostream>
#include <string>
#include <vector>
using namespace std;
const long long MOD = 1000000007;
// [region solve]
long long countCuts(const string& text, const vector<string>& words) {
    int n = (int)text.size();
    // ways[i] = number of ways to write the first i letters of the text as a sequence of words
    vector<long long> ways(n + 1, 0);
    ways[0] = 1;                                            // the empty start: nothing written yet
    for (int i = 1; i <= n; ++i)
        for (const string& w : words) {
            int len = (int)w.size();
            if (len <= i && text.compare(i - len, len, w) == 0)   // the word w ends exactly at position i
                ways[i] = (ways[i] + ways[i - len]) % MOD;
        }
    return ways[n];
}
// [endregion]

int main() {
    string text;
    int m;
    cin >> text >> m;
    vector<string> words(m);
    for (auto& w : words) cin >> w;
    cout << countCuts(text, words) << "\n";
}
