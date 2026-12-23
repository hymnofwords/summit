// SRC-04.02: n queens. Place one queen per row, and let the columns and diagonals already used say where the next may go.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region queens-count]
// Count the ways to put n queens on an n x n board so that no two attack each other.
// Row y gets a queen in column x only if column x and both diagonals through (y, x) are free.
// Cells on one "down-right" diagonal share x - y; cells on one "down-left" diagonal share x + y.
struct Queens {
    int n;
    vector<char> column, diag1, diag2;
    ll count = 0;
    long long calls = 0;
    explicit Queens(int size) : n(size), column(size, 0), diag1(2 * size, 0), diag2(2 * size, 0) {}
    void place(int y) {
        ++calls;
        if (y == n) { ++count; return; }
        for (int x = 0; x < n; ++x) {
            if (column[x] || diag1[x + y] || diag2[x - y + n - 1]) continue;       // attacked: skip
            column[x] = diag1[x + y] = diag2[x - y + n - 1] = 1;                   // choose
            place(y + 1);
            column[x] = diag1[x + y] = diag2[x - y + n - 1] = 0;                   // undo
        }
    }
};
// [endregion]

// [region queens-first]
// The first solution in row-by-row order, as the column of the queen in each row. Empty if there is none.
// Returning true all the way up stops the whole search as soon as one answer exists.
struct FirstQueens {
    int n;
    vector<int> at;                       // at[y] = column of the queen in row y
    vector<char> column, diag1, diag2;
    explicit FirstQueens(int size) : n(size), column(size, 0), diag1(2 * size, 0), diag2(2 * size, 0) {}
    bool place(int y) {
        if (y == n) return true;
        for (int x = 0; x < n; ++x) {
            if (column[x] || diag1[x + y] || diag2[x - y + n - 1]) continue;
            column[x] = diag1[x + y] = diag2[x - y + n - 1] = 1;
            at.push_back(x);
            if (place(y + 1)) return true;            // keep everything in place: this is the answer
            at.pop_back();
            column[x] = diag1[x + y] = diag2[x - y + n - 1] = 0;
        }
        return false;
    }
};
// [endregion]

// [region queens-bitmask]
// The same search with three bit masks instead of three arrays. Bit x of `cols` is set when column x is used,
// and the two diagonal masks slide one step each row.
ll queensMask(int n, unsigned cols, unsigned d1, unsigned d2, int y) {
    if (y == n) return 1;
    ll total = 0;
    unsigned free = ~(cols | d1 | d2) & ((1u << n) - 1);          // columns still allowed in this row
    while (free) {
        unsigned bit = free & (0u - free);                         // lowest free column
        free ^= bit;
        total += queensMask(n, cols | bit, ((d1 | bit) << 1) & ((1u << n) - 1), (d2 | bit) >> 1, y + 1);
    }
    return total;
}
// [endregion]

// [region brute-queens]
// A second opinion: try every permutation (one queen in each row and each column) and test the diagonals.
ll bruteQueens(int n) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    ll count = 0;
    do {
        bool ok = true;
        for (int i = 0; i < n && ok; ++i)
            for (int j = i + 1; j < n; ++j)
                if (abs(p[i] - p[j]) == j - i) { ok = false; break; }
        count += ok;
    } while (next_permutation(p.begin(), p.end()));
    return count;
}
// [endregion]

int main() {
    cout << "Ways to place n queens:\n\n| n | solutions | calls of place() | n! rows-and-columns candidates |\n|---:|---:|---:|---:|\n";
    ll fact = 1;
    const ll known[] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724};
    for (int n = 1; n <= 10; ++n) {
        fact *= n;
        Queens q(n);
        q.place(0);
        cout << "| " << n << " | " << q.count << " | " << q.calls << " | " << fact << " |\n";
        assert(q.count == known[n]);
        assert(queensMask(n, 0, 0, 0, 0) == q.count);
        if (n <= 8) assert(bruteQueens(n) == q.count);
    }
    cout << "\nFirst solutions in row order (the number is the column of the queen in each row):\n\n| n | first solution |\n|---:|---|\n";
    for (int n : {1, 2, 3, 4, 5, 6, 8}) {
        FirstQueens f(n);
        bool ok = f.place(0);
        string text;
        for (int c : f.at) text += to_string(c) + " ";
        cout << "| " << n << " | " << (ok ? text : string("none")) << " |\n";
        assert(ok == (known[n] > 0));
    }
    FirstQueens f(4);
    f.place(0);
    assert((f.at == vector<int>{1, 3, 0, 2}));
    cout << "\nFor 4 queens the board is\n\n";
    for (int y = 0; y < 4; ++y) {
        string row;
        for (int x = 0; x < 4; ++x) row += (f.at[y] == x ? 'Q' : '.');
        cout << "    " << row << "\n";
    }
    cout << "\nThe array search, the bit-mask search and the permutation check agree on every board size they all cover.\n";
}
