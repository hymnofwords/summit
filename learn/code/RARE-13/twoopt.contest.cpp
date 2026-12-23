#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
ll dist(const pair<int, int>& a, const pair<int, int>& b) {          // rounded to an integer
    double dx = a.first - b.first, dy = a.second - b.second;
    return llround(sqrt(dx * dx + dy * dy));
}
// change in tour length if positions i..j (1 <= i <= j < n) are reversed: only two edges change
ll twoOptDelta(const vector<pair<int, int>>& p, const vector<int>& tour, int i, int j) {
    int n = tour.size();
    int a = tour[i - 1], b = tour[i], c = tour[j], d = tour[(j + 1) % n];
    return dist(p[a], p[c]) + dist(p[b], p[d]) - dist(p[a], p[b]) - dist(p[c], p[d]);
}
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<pair<int, int>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    vector<int> tour(n);
    iota(tour.begin(), tour.end(), 0);
    ll length = 0;
    for (int i = 0; i < n; ++i) length += dist(p[i], p[(i + 1) % n]);
    while (q--) {
        int i, j;
        cin >> i >> j;
        length += twoOptDelta(p, tour, i, j);
        reverse(tour.begin() + i, tour.begin() + j + 1);
        cout << length << "\n";
    }
}
