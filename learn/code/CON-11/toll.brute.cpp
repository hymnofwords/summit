#include <bits/stdc++.h>
using namespace std;
// [region brute]
struct Road { int a, b, price; };

// try every route that visits no town twice; on one route the vouchers go on the dearest roads
void walk(int town, int n, int k, const vector<Road>& roads, vector<int>& seen, vector<int>& paid, int& best) {
    if (town == n) {
        vector<int> p = paid;
        sort(p.rbegin(), p.rend());
        int level = k < (int)p.size() ? p[k] : 0;
        if (best < 0 || level < best) best = level;
        return;
    }
    for (auto [a, b, price] : roads)
        for (auto [from, to] : {pair{a, b}, pair{b, a}})
            if (from == town && !seen[to]) {
                seen[to] = 1, paid.push_back(price);
                walk(to, n, k, roads, seen, paid, best);
                seen[to] = 0, paid.pop_back();
            }
}
// [endregion]
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<Road> roads(m);
    for (auto& r : roads) cin >> r.a >> r.b >> r.price;
    vector<int> seen(n + 1, 0), paid;
    seen[1] = 1;
    int best = -1;
    walk(1, n, k, roads, seen, paid, best);
    cout << best << "\n";
}
