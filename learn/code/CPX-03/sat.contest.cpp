#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// a literal is +v (variable v is true) or -v (variable v is false), v = 1..n
bool satisfies(const vector<vector<int>>& clauses, unsigned long long bits) {
    for (const auto& c : clauses) {
        bool ok = false;
        for (int lit : c) ok = ok || (((bits >> (abs(lit) - 1)) & 1) == (lit > 0));
        if (!ok) return false;
    }
    return true;
}
// try all 2^n assignments; return the first that works, or -1
long long solveSat(int n, const vector<vector<int>>& clauses) {
    for (long long bits = 0; bits < (1LL << n); ++bits)
        if (satisfies(clauses, bits)) return bits;
    return -1;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> clauses(m);
    for (auto& c : clauses) {
        int k;
        cin >> k;
        c.resize(k);
        for (int& lit : c) cin >> lit;
    }
    cout << solveSat(n, clauses) << "\n";
}
