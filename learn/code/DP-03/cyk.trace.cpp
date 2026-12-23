#include <bits/stdc++.h>
using namespace std;
// Grammar: 0 = S, 1 = A, 2 = B, 3 = T.  S -> A B | A T,  T -> S B,  A -> a,  B -> b.  Word aabb.
int main() {
    const char* name = "SABT";
    vector<array<int, 3>> R = {{0, 1, 2}, {0, 1, 3}, {3, 0, 2}};
    vector<pair<int, char>> L = {{1, 'a'}, {2, 'b'}};
    string w = "aabb";
    int n = w.size(), m = 4;
    vector<vector<vector<long long>>> f(n, vector<vector<long long>>(n, vector<long long>(m, 0)));
    for (int i = 0; i < n; ++i) for (auto& [a, ch] : L) if (ch == w[i]) f[i][i][a]++;
    for (int len = 2; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            for (auto& rule : R) for (int k = l; k < r; ++k) f[l][r][rule[0]] += f[l][k][rule[1]] * f[k + 1][r][rule[2]];
        }
    printf("Rules: S -> A B, S -> A T, T -> S B, A -> a, B -> b. Word aabb. Each cell lists the nonterminals that can produce those letters (with the number of trees).\n\n");
    printf("| length | letters | which letters | nonterminals |\n|:---:|:---:|:---:|:---|\n");
    for (int len = 1; len <= n; ++len)
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            string cell;
            for (int A = 0; A < m; ++A) if (f[l][r][A]) cell += string(1, name[A]) + (f[l][r][A] > 1 ? "x" + to_string(f[l][r][A]) : "") + " ";
            if (cell.empty()) cell = "none";
            printf("| %d | %s | %d..%d | %s |\n", len, w.substr(l, len).c_str(), l, r, cell.c_str());
        }
    printf("\nS appears in the cell for the whole word with %lld tree(s), so the word is in the language.\n", f[0][n - 1][0]);
}
