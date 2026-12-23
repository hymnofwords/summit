#include <bits/stdc++.h>
using namespace std;
// Cells computed and cells stored by the full table, the two-row version and the divide-and-conquer version, for the LCS length.
long long cells = 0;
vector<int> lastRow(const string& a, const string& b) {
    vector<int> prev(b.size() + 1, 0), cur(b.size() + 1, 0);
    for (char c : a) {
        for (size_t j = 1; j <= b.size(); ++j) ++cells, cur[j] = c == b[j - 1] ? prev[j - 1] + 1 : max(prev[j], cur[j - 1]);
        swap(prev, cur);
    }
    return prev;
}
int lcsLinear(const string& a, const string& b) {   // length through the divide and conquer, counting cells
    if (a.empty() || b.empty()) return 0;
    if (a.size() == 1) return b.find(a[0]) == string::npos ? 0 : 1;
    size_t mid = a.size() / 2;
    vector<int> left = lastRow(a.substr(0, mid), b);
    string aTail(a.rbegin(), a.rbegin() + (a.size() - mid)), bRev(b.rbegin(), b.rend());
    vector<int> right = lastRow(aTail, bRev);
    size_t cut = 0; int best = -1;
    for (size_t j = 0; j <= b.size(); ++j) if (left[j] + right[b.size() - j] > best) best = left[j] + right[b.size() - j], cut = j;
    return lcsLinear(a.substr(0, mid), b.substr(0, cut)) + lcsLinear(a.substr(mid), b.substr(cut));
}
int main() {
    mt19937_64 rng(20270602);
    printf("| n = m | full table: cells stored, computed | two rows: cells stored, computed | divide and conquer: cells stored, computed | computed vs full table | same length? |\n|---:|---:|:---|:---|---:|:---|\n");
    for (int n : {100, 500, 1000, 2000}) {
        string a, b;
        for (int i = 0; i < n; ++i) a += 'a' + rng() % 4, b += 'a' + rng() % 4;
        cells = 0;
        int one = lastRow(a, b)[n];
        long long twoRow = cells;
        cells = 0;
        int two = lcsLinear(a, b);
        long long dc = cells;
        long long full = (long long)n * n;
        printf("| %d | %lld, %lld | %d, %lld | %d, %lld | %.2f times | %s |\n", n, (long long)(n + 1) * (n + 1), full, 2 * (n + 1), twoRow, 4 * (n + 1), dc, (double)dc / full, one == two ? "yes" : "NO");
    }
}
