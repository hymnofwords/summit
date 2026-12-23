#include <bits/stdc++.h>
using namespace std;
int main() {
    string a = "FLOUR", b = "FLOWER";
    int n = a.size(), m = b.size();
    vector<vector<int>> d(n + 1, vector<int>(m + 1));
    for (int i = 0; i <= n; ++i) d[i][0] = i;
    for (int j = 0; j <= m; ++j) d[0][j] = j;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) d[i][j] = min({d[i - 1][j] + 1, d[i][j - 1] + 1, d[i - 1][j - 1] + (a[i - 1] == b[j - 1] ? 0 : 1)});
    printf("Turning %s into %s. Cell (i, j) is the fewest edits to turn the first i letters of the first word into the first j letters of the second.\n\n| |  | ", a.c_str(), b.c_str());
    for (char c : b) printf("%c | ", c);
    printf("\n|:---|:---:|");
    for (int j = 0; j < m; ++j) printf(":---:|");
    printf("\n");
    for (int i = 0; i <= n; ++i) {
        printf("| %s | ", i ? string(1, a[i - 1]).c_str() : "(empty)");
        for (int j = 0; j <= m; ++j) printf("%d | ", d[i][j]);
        printf("\n");
    }
    printf("\nThe answer is %d, in the bottom-right cell: replace U by W, then insert E.\n", d[n][m]);
}
