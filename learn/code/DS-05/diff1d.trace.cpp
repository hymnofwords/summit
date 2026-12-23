#include <bits/stdc++.h>
using namespace std;
// Eight beds, three waterings: +3 on beds 1..4, +2 on beds 3..6, -1 on beds 5..7 (0-based, inclusive).
int main() {
    int n = 8;
    vector<array<int, 3>> adds = {{1, 4, 3}, {3, 6, 2}, {5, 7, -1}};
    vector<int> d(n + 1, 0);
    auto show = [&](const string& title) {
        cout << "| " << title; for (int i = 0; i <= n; ++i) cout << " | " << d[i]; cout << " |\n";
    };
    cout << "| after | d[0] | d[1] | d[2] | d[3] | d[4] | d[5] | d[6] | d[7] | d[8] |\n|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|\n";
    show("start");
    for (auto [l, r, v] : adds) {
        d[l] += v; d[r + 1] -= v;
        show("add " + string(v > 0 ? "+" : "") + to_string(v) + " on " + to_string(l) + ".." + to_string(r));
    }
    cout << "\nThe running total of `d` gives the final values:\n\n| bed | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |\n|---|---:|---:|---:|---:|---:|---:|---:|---:|\n| value";
    int run = 0;
    for (int i = 0; i < n; ++i) { run += d[i]; cout << " | " << run; }
    cout << " |\n";
}
