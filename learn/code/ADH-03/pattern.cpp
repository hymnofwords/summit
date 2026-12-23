// ADH-03.03: turn what the small cases show into a rule that works for every size.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static bool validMarks(const vector<string>& g, int n, int k) {
    vector<int> col(n, 0);
    for (const string& row : g) {
        int ones = 0;
        for (int c = 0; c < n; ++c)
            if (row[c] == '1') { ++ones; ++col[c]; }
        if (ones != k) return false;
    }
    return (int)g.size() == n && all_of(col.begin(), col.end(), [&](int c) { return c == k; });
}

// [region cyclic-diagonals]
// k marks in every row and column: put the marks on k neighbouring wrapped diagonals.
// Row i gets columns i, i+1, ..., i+k-1 (counted round the edge). Needs 0 <= k <= n.
vector<string> diagonalMarks(int n, int k) {
    vector<string> g(n, string(n, '0'));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < k; ++j) g[i][(i + j) % n] = '1';
    return g;
}
// [endregion]

// [region double-a-grid]
// From a good n by n grid make a good 2n by 2n grid with the same k: two copies, one in each of two opposite corners.
vector<string> doubleGrid(const vector<string>& g) {
    int n = g.size();
    vector<string> big(2 * n, string(2 * n, '0'));
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c) {
            big[r][c] = g[r][c];
            big[n + r][n + c] = g[r][c];
        }
    return big;
}
// [endregion]

// [region zigzag]
// Arrange 1..n so that the gaps between neighbours are all different: 1, n, 2, n-1, 3, ...
// The gaps are n-1, n-2, ..., 1.
vector<int> zigzag(int n) {
    vector<int> p;
    int lo = 1, hi = n;
    while (lo <= hi) {
        p.push_back(lo++);
        if (lo <= hi) p.push_back(hi--);
    }
    return p;
}
// [endregion]

// [region odd-magic-square]
// An n by n square (n odd) holding 1..n*n in which every row, column and diagonal has the same sum.
// Start in the middle of the top row, and keep stepping up and to the right (wrapping round the edges).
// If the cell is taken, step down one row from the cell you just filled instead.
vector<vector<int>> oddMagicSquare(int n) {
    vector<vector<int>> m(n, vector<int>(n, 0));
    int r = 0, c = n / 2;
    for (int v = 1; v <= n * n; ++v) {
        m[r][c] = v;
        int nr = (r - 1 + n) % n, nc = (c + 1) % n;
        if (m[nr][nc] != 0) { nr = (r + 1) % n; nc = c; }
        r = nr; c = nc;
    }
    return m;
}
// [endregion]

static bool isMagic(const vector<vector<int>>& m) {
    int n = m.size();
    int target = n * (n * n + 1) / 2;
    set<int> seen;
    int d1 = 0, d2 = 0;
    for (int i = 0; i < n; ++i) {
        int rs = 0, cs = 0;
        for (int j = 0; j < n; ++j) { rs += m[i][j]; cs += m[j][i]; seen.insert(m[i][j]); }
        if (rs != target || cs != target) return false;
        d1 += m[i][i]; d2 += m[i][n - 1 - i];
    }
    return d1 == target && d2 == target && (int)seen.size() == n * n && *seen.begin() == 1 && *seen.rbegin() == n * n;
}

int main() {
    cout << "Marks on wrapped diagonals (n = 5, k = 2):\n\n";
    for (const string& row : diagonalMarks(5, 2)) cout << row << "\n";
    cout << "\nDoubling the 3 by 3 grid with k = 2 gives a 6 by 6 grid with k = 2:\n\n";
    auto six = doubleGrid(diagonalMarks(3, 2));
    for (const string& row : six) cout << row << "\n";
    assert(validMarks(six, 6, 2));

    cout << "\nThe odd magic squares for n = 3 and n = 5 (every row, column and diagonal adds up to 15 and 65):\n\n";
    for (int n : {3, 5}) {
        auto m = oddMagicSquare(n);
        for (auto& row : m) {
            for (int v : row) cout << setw(3) << v;
            cout << "\n";
        }
        cout << "\n";
        assert(isMagic(m));
    }
    assert((oddMagicSquare(3) == vector<vector<int>>{{8, 1, 6}, {3, 5, 7}, {4, 9, 2}}));

    auto z = zigzag(8);
    cout << "Zigzag for n = 8:";
    for (int v : z) cout << " " << v;
    cout << "\n\nGaps between neighbours:";
    for (size_t i = 0; i + 1 < z.size(); ++i) cout << " " << abs(z[i] - z[i + 1]);
    cout << "\n\n";
    assert((z == vector<int>{1, 8, 2, 7, 3, 6, 4, 5}));

    for (int n = 1; n <= 40; ++n) {
        for (int k = 0; k <= n; ++k) assert(validMarks(diagonalMarks(n, k), n, k));
        if (n <= 20) for (int k = 1; k <= n; ++k) assert(validMarks(doubleGrid(diagonalMarks(n, k)), 2 * n, k));
        auto p = zigzag(n);
        vector<int> sorted = p;
        sort(sorted.begin(), sorted.end());
        for (int i = 0; i < n; ++i) assert(sorted[i] == i + 1);
        set<int> gaps;
        for (int i = 0; i + 1 < n; ++i) gaps.insert(abs(p[i] - p[i + 1]));
        assert((int)gaps.size() == n - 1);
        if (n % 2 == 1) assert(isMagic(oddMagicSquare(n)));
    }
    cout << "Diagonal grids, doubled grids, zigzags and odd magic squares were all verified by a checker for every size up to 40.\n";
}
