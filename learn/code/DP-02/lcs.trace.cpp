#include <bits/stdc++.h>
using namespace std;
// LCS table of two short words and the walk back from the corner.
int main() {
    string a = "BANANA", b = "ATANA";
    int n = a.size(), m = b.size();
    vector<vector<int>> len(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) len[i][j] = a[i - 1] == b[j - 1] ? len[i - 1][j - 1] + 1 : max(len[i - 1][j], len[i][j - 1]);
    printf("Words a = %s (rows) and b = %s (columns). Cell (i, j) holds the length of a longest common subsequence of the first i letters of a and the first j letters of b.\n\n| |  | ", a.c_str(), b.c_str());
    for (char c : b) printf("%c | ", c);
    printf("\n|:---|:---:|");
    for (int j = 0; j < m; ++j) printf(":---:|");
    printf("\n| (empty) | 0 |");
    for (int j = 1; j <= m; ++j) printf(" %d |", len[0][j]);
    printf("\n");
    for (int i = 1; i <= n; ++i) {
        printf("| %c | %d |", a[i - 1], len[i][0]);
        for (int j = 1; j <= m; ++j) printf(" %d |", len[i][j]);
        printf("\n");
    }
    string out;
    vector<string> steps;
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) { steps.push_back("(" + to_string(i) + "," + to_string(j) + ") letters match: take " + string(1, a[i - 1])); out += a[i - 1]; --i, --j; }
        else if (len[i - 1][j] >= len[i][j - 1]) { steps.push_back("(" + to_string(i) + "," + to_string(j) + ") no match: go up"); --i; }
        else { steps.push_back("(" + to_string(i) + "," + to_string(j) + ") no match: go left"); --j; }
    }
    printf("\nThe length is %d, in the bottom-right cell. Walking back from that cell:\n\n", len[n][m]);
    for (auto& s : steps) printf("- %s\n", s.c_str());
    reverse(out.begin(), out.end());
    printf("\nThe letters taken, read forwards, are %s.\n", out.c_str());
}
