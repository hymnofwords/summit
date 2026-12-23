#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// leftmost minimum of every row of a Monge matrix; the column of the minimum never moves left
void rowMinima(const vector<vector<ll>>& a, int rowLo, int rowHi, int colLo, int colHi, vector<int>& where) {
    if (rowLo > rowHi) return;
    int mid = (rowLo + rowHi) / 2, best = colLo;
    for (int c = colLo + 1; c <= colHi; ++c)
        if (a[mid][c] < a[mid][best]) best = c;
    where[mid] = best;
    rowMinima(a, rowLo, mid - 1, colLo, best, where);
    rowMinima(a, mid + 1, rowHi, best, colHi, where);
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<ll>> a(n, vector<ll>(m));
    for (auto& row : a)
        for (auto& x : row) cin >> x;
    vector<int> where(n);
    rowMinima(a, 0, n - 1, 0, m - 1, where);
    for (int c : where) cout << c + 1 << " ";
    cout << "\n";
}
