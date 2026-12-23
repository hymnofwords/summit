// ADH-03.02: look at tiny cases first. Grids with exactly k marks in every row and every column.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region check-grid]
// A grid of '0' and '1' rows is good when every row and every column holds exactly k ones.
bool validMarks(const vector<string>& g, int n, int k) {
    if ((int)g.size() != n) return false;
    vector<int> col(n, 0);
    for (const string& row : g) {
        if ((int)row.size() != n) return false;
        int ones = 0;
        for (int c = 0; c < n; ++c) {
            if (row[c] == '1') { ++ones; ++col[c]; }
        }
        if (ones != k) return false;
    }
    return all_of(col.begin(), col.end(), [&](int c) { return c == k; });
}
// [endregion]

// [region count-and-list]
// Fill the grid one row at a time. A row is a bit mask with exactly k ones; remember how many ones each column has so far.
struct Search {
    int n, k;
    vector<int> colCount;
    vector<string> rows;
    ll count = 0;
    vector<string> first;                      // the first complete grid found, rows tried in increasing order
    Search(int n_, int k_) : n(n_), k(k_), colCount(n_, 0) {}
    void go(int r) {
        if (r == n) {
            if (count == 0) first = rows;
            ++count;
            return;
        }
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (__builtin_popcount(mask) != k) continue;
            bool ok = true;
            for (int c = 0; c < n && ok; ++c)
                if ((mask >> (n - 1 - c)) & 1 && colCount[c] + 1 > k) ok = false;   // leftmost column is the top bit, so rows read as binary text
            if (!ok) continue;
            string row(n, '0');
            for (int c = 0; c < n; ++c)
                if ((mask >> (n - 1 - c)) & 1) { row[c] = '1'; ++colCount[c]; }
            rows.push_back(row);
            go(r + 1);
            rows.pop_back();
            for (int c = 0; c < n; ++c)
                if (row[c] == '1') --colCount[c];
        }
    }
};
// [endregion]

// [region smallest-grid]
// The smallest solution when the rows are compared as text, or an empty list if none exists.
vector<string> smallestMarks(int n, int k) {
    Search s(n, k);
    s.go(0);
    return s.first;
}
ll countMarks(int n, int k) {
    Search s(n, k);
    s.go(0);
    return s.count;
}
// [endregion]

static ll countByBruteForce(int n, int k) {      // every 0/1 grid of n*n cells, n <= 4
    ll good = 0;
    for (int bitsAll = 0; bitsAll < (1 << (n * n)); ++bitsAll) {
        vector<string> g(n, string(n, '0'));
        for (int i = 0; i < n * n; ++i)
            if ((bitsAll >> i) & 1) g[i / n][i % n] = '1';
        good += validMarks(g, n, k);
    }
    return good;
}

int main() {
    cout << "Number of grids with exactly k marks in every row and column:\n\n| n | k = 1 | k = 2 |\n|---:|---:|---:|\n";
    vector<vector<ll>> table;
    for (int n = 1; n <= 5; ++n) {
        ll a = countMarks(n, 1), b = countMarks(n, 2);
        cout << "| " << n << " | " << a << " | " << b << " |\n";
        table.push_back({a, b});
    }
    assert((table[0] == vector<ll>{1, 0}) && (table[1] == vector<ll>{2, 1}) && (table[2] == vector<ll>{6, 6}) && (table[3] == vector<ll>{24, 90}) && (table[4] == vector<ll>{120, 2040}));
    cout << "\nThe smallest grids (rows compared as text):\n\n";
    for (auto nk : vector<pair<int, int>>{{2, 2}, {3, 2}, {4, 2}}) {
        auto g = smallestMarks(nk.first, nk.second);
        cout << "n = " << nk.first << ", k = " << nk.second << ":";
        for (const string& row : g) cout << " " << row;
        cout << "\n\n";
        assert(validMarks(g, nk.first, nk.second));
    }
    assert((smallestMarks(3, 2) == vector<string>{"011", "101", "110"}));
    assert((smallestMarks(4, 2) == vector<string>{"0011", "0011", "1100", "1100"}));
    assert(smallestMarks(3, 4).empty() && smallestMarks(1, 2).empty());

    for (int n = 1; n <= 4; ++n)
        for (int k = 0; k <= n; ++k) assert(countMarks(n, k) == countByBruteForce(n, k));
    cout << "The row-by-row search matched a count over all 2^(n*n) grids for every n up to 4 and every k, and the smallest grids pass the checker.\n";
}
