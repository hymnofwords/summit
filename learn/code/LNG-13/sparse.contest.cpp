#include <bits/stdc++.h>
using namespace std;

int main() {
    int rows, cols, k, q;
    cin >> rows >> cols >> k >> q;
    vector<pair<long long, int>> cell(k);
    for (auto& [key, v] : cell) { long long r, c; cin >> r >> c >> v; key = r * cols + c; }
    sort(cell.begin(), cell.end());
    while (q--) {
        long long r, c;
        cin >> r >> c;
        auto it = lower_bound(cell.begin(), cell.end(), pair<long long, int>(r * cols + c, INT_MIN));
        cout << (it != cell.end() && it->first == r * cols + c ? it->second : -1) << "\n";
    }
}
