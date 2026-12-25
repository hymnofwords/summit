#include <bits/stdc++.h>
using namespace std;

// Exact cover: choose rows so that every column is covered exactly once.
struct DLX {
    vector<int> L, R, U, D, col, row, size;
    DLX(int columns) : size(columns + 1, 0) {
        for (int i = 0; i <= columns; i++) {   // node 0 is the root, 1..columns are headers
            L.push_back(i ? i - 1 : columns);
            R.push_back(i == columns ? 0 : i + 1);
            U.push_back(i); D.push_back(i);
            col.push_back(i); row.push_back(-1);
        }
    }
    void addRow(int id, const vector<int>& cols) {   // columns numbered from 1
        int first = -1;
        for (int c : cols) {
            int x = L.size();
            col.push_back(c); row.push_back(id);
            U.push_back(U[c]); D.push_back(c);
            D[U[c]] = x; U[c] = x; size[c]++;
            if (first < 0) { first = x; L.push_back(x); R.push_back(x); }
            else {
                L.push_back(L[first]); R.push_back(first);
                R[L[first]] = x; L[first] = x;
            }
        }
    }
    void cover(int c) {
        R[L[c]] = R[c]; L[R[c]] = L[c];
        for (int i = D[c]; i != c; i = D[i])
            for (int j = R[i]; j != i; j = R[j]) {
                D[U[j]] = D[j]; U[D[j]] = U[j]; size[col[j]]--;
            }
    }
    void uncover(int c) {                             // exactly the reverse order
        for (int i = U[c]; i != c; i = U[i])
            for (int j = L[i]; j != i; j = L[j]) {
                size[col[j]]++; D[U[j]] = j; U[D[j]] = j;
            }
        R[L[c]] = c; L[R[c]] = c;
    }
    long long count() {
        if (R[0] == 0) return 1;                      // nothing left to cover
        int c = R[0];
        for (int j = R[c]; j; j = R[j])
            if (size[j] < size[c]) c = j;             // fewest choices first
        if (size[c] == 0) return 0;
        long long total = 0;
        cover(c);
        for (int i = D[c]; i != c; i = D[i]) {
            for (int j = R[i]; j != i; j = R[j]) cover(col[j]);
            total += count();
            for (int j = L[i]; j != i; j = L[j]) uncover(col[j]);
        }
        uncover(c);
        return total;
    }
};

int main() {
    int n, m;                      // n columns, m rows
    cin >> n >> m;
    DLX d(n);
    for (int i = 0; i < m; i++) {
        int k; cin >> k;
        vector<int> cols(k);
        for (int& c : cols) cin >> c;
        d.addRow(i, cols);
    }
    cout << d.count() << '\n';
}
