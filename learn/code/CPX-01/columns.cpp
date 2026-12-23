#include <bits/stdc++.h>
using namespace std;
using Clock = chrono::steady_clock;
static double since(Clock::time_point t) { return chrono::duration<double>(Clock::now() - t).count(); }

vector<long long> columnSumsSlow(const vector<vector<int>>& g) {
    int n = (int)g.size();
    vector<long long> sums(n, 0);
    for (int col = 0; col < n; ++col)
        for (int row = 0; row < n; ++row) sums[col] += g[row][col];
    return sums;
}
vector<long long> columnSumsFast(const vector<vector<int>>& g) {
    int n = (int)g.size();
    vector<long long> sums(n, 0);
    for (int row = 0; row < n; ++row)
        for (int col = 0; col < n; ++col) sums[col] += g[row][col];
    return sums;
}
int main() {
    mt19937 rng(2);
    cout << "Column sums of an n x n grid of ints (same work, two loop orders)\n\n";
    cout << setw(8) << "n" << setw(12) << "grid size" << setw(18) << "column by column" << setw(14) << "row by row" << setw(10) << "ratio" << setw(8) << "same" << "\n";
    for (int n : {250, 500, 1000, 2000, 4000}) {
        vector<vector<int>> g(n, vector<int>(n));
        for (auto& row : g) for (int& x : row) x = (int)(rng() & 1023);
        auto t = Clock::now();
        auto a = columnSumsSlow(g);
        double slow = since(t);
        t = Clock::now();
        auto b = columnSumsFast(g);
        double fast = since(t);
        string size = to_string((long long)n * n * 4 / 1024) + " KiB";
        cout << setw(8) << n << setw(12) << size << setw(18) << fixed << setprecision(4) << slow << setw(14) << fast << setw(9) << setprecision(1) << slow / fast << "x" << setw(8) << (a == b ? "yes" : "NO") << "\n";
    }
}
