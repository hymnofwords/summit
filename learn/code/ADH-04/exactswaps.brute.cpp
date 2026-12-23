#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long k;
    scanf("%d %lld", &n, &k);
    vector<int> p(n);
    for (auto& x : p) scanf("%d", &x);
    set<vector<int>> layer = {p};                            // all arrangements reachable in exactly t moves
    for (long long t = 0; t < k; ++t) {
        set<vector<int>> next;
        for (auto v : layer)
            for (int i = 0; i + 1 < n; ++i) {
                swap(v[i], v[i + 1]);
                next.insert(v);
                swap(v[i], v[i + 1]);
            }
        layer = next;
    }
    vector<int> goal(n);
    iota(goal.begin(), goal.end(), 1);
    puts(layer.count(goal) ? "YES" : "NO");
}
