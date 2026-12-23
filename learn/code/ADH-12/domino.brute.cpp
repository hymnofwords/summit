#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m, r1, c1, r2, c2;
    cin >> n >> m >> r1 >> c1 >> r2 >> c2;
    unsigned long long full = (1ULL << (n * m)) - 1;
    unsigned long long start = (1ULL << (r1 * m + c1)) | (1ULL << (r2 * m + c2));
    set<unsigned long long> dead;
    function<bool(unsigned long long)> go = [&](unsigned long long used) {
        if (used == full) return true;
        if (dead.count(used)) return false;
        int p = __builtin_ctzll(~used);
        int r = p / m, c = p % m;
        if (c + 1 < m && !(used >> (p + 1) & 1) && go(used | (3ULL << p))) return true;
        if (r + 1 < n && !(used >> (p + m) & 1) && go(used | (1ULL << p) | (1ULL << (p + m)))) return true;
        dead.insert(used);
        return false;
    };
    cout << (go(start) ? "YES" : "NO") << "\n";
}
