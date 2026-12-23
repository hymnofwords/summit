#include <bits/stdc++.h>
using namespace std;
// Divisor lists for 1..12 built by the harmonic loop.
int main() {
    int n = 12;
    vector<vector<int>> div(n + 1);
    printf("| d | multiples visited | work so far |\n|---:|---|---:|\n");
    int work = 0;
    for (int d = 1; d <= n; ++d) {
        string v;
        for (int m = d; m <= n; m += d) { div[m].push_back(d); v += (v.empty() ? "" : ", ") + to_string(m); ++work; }
        printf("| %d | %s | %d |\n", d, v.c_str(), work);
    }
    printf("\n| m | divisors of m (already sorted) |\n|---:|---|\n");
    for (int m = 1; m <= n; ++m) {
        string v;
        for (int x : div[m]) v += (v.empty() ? "" : ", ") + to_string(x);
        printf("| %d | %s |\n", m, v.c_str());
    }
}
