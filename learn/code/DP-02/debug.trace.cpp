#include <bits/stdc++.h>
using namespace std;
// A buggy edit distance (the first column forgotten) next to the right one, for "cat" to "at". The first different cell shows the bug.
vector<vector<int>> table(const string& a, const string& b, bool buggy) {
    vector<vector<int>> d(a.size() + 1, vector<int>(b.size() + 1, 0));
    for (size_t i = 0; i <= a.size(); ++i) d[i][0] = buggy ? 0 : (int)i;
    for (size_t j = 0; j <= b.size(); ++j) d[0][j] = j;
    for (size_t i = 1; i <= a.size(); ++i)
        for (size_t j = 1; j <= b.size(); ++j)
            d[i][j] = min({d[i - 1][j] + 1, d[i][j - 1] + 1, d[i - 1][j - 1] + (a[i - 1] == b[j - 1] ? 0 : 1)});
    return d;
}
int main() {
    string a = "cat", b = "at";
    auto good = table(a, b, false), bad = table(a, b, true);
    printf("Turning %s into %s. The expected answer is 1 (delete the c). Left: the buggy program. Right: the correct table.\n\n| row | buggy: j = 0, 1, 2 | correct: j = 0, 1, 2 | same? |\n|:---:|:---|:---|:---:|\n", a.c_str(), b.c_str());
    int firstRow = -1, firstCol = -1;
    for (size_t i = 0; i <= a.size(); ++i) {
        string x, y;
        for (size_t j = 0; j <= b.size(); ++j) {
            x += to_string(bad[i][j]) + (j < b.size() ? " " : "");
            y += to_string(good[i][j]) + (j < b.size() ? " " : "");
            if (bad[i][j] != good[i][j] && firstRow < 0) firstRow = i, firstCol = j;
        }
        printf("| %zu | %s | %s | %s |\n", i, x.c_str(), y.c_str(), x == y ? "yes" : "no");
    }
    printf("\nThe buggy program answers %d, the right answer is %d. Reading the tables row by row, the first cell that differs is row %d, column %d: it is in the first column, whose value should be %d (delete that many letters) but is %d. Every wrong cell below and to the right comes from that one.\n",
           bad[a.size()][b.size()], good[a.size()][b.size()], firstRow, firstCol, firstRow, bad[firstRow][firstCol]);
}
