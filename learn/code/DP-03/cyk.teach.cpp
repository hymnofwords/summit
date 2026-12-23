// Parsing, teaching version (CYK with counting). A grammar in two-part form has nonterminals 0..m-1 (0 is the start), rules A -> B C and
// rules A -> letter. Count the parse trees of a word, modulo 998244353 (two trees differ if their shapes or rules differ).
// Input: m, b, then b lines "A B C", then t, then t lines "A letter", then the word.
#include <iostream>
#include <string>
#include <vector>
using namespace std;
const long long MOD = 998244353;
struct Pair { int a, b, c; };
struct Single { int a; char ch; };
// [region solve]
long long countParses(int m, const vector<Pair>& pairs, const vector<Single>& singles, const string& w) {
    int n = w.size();
    // ways[l][r][A] = number of trees with root A that read exactly the letters l..r.
    vector<vector<vector<long long>>> ways(n, vector<vector<long long>>(n, vector<long long>(m, 0)));
    for (int i = 0; i < n; ++i)                              // length 1: only letter rules apply
        for (const Single& s : singles)
            if (s.ch == w[i]) ways[i][i][s.a] = (ways[i][i][s.a] + 1) % MOD;
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            for (const Pair& p : pairs) {                    // rule A -> B C
                for (int k = l; k < r; ++k) {                // B reads l..k, C reads k+1..r
                    long long both = ways[l][k][p.b] * ways[k + 1][r][p.c] % MOD;
                    ways[l][r][p.a] = (ways[l][r][p.a] + both) % MOD;
                }
            }
        }
    }
    return ways[0][n - 1][0];
}
// [endregion]

int main() {
    int m, b, t;
    cin >> m >> b;
    vector<Pair> pairs(b);
    for (auto& p : pairs) cin >> p.a >> p.b >> p.c;
    cin >> t;
    vector<Single> singles(t);
    for (auto& s : singles) cin >> s.a >> s.ch;
    string w;
    cin >> w;
    cout << countParses(m, pairs, singles, w) << "\n";
}
