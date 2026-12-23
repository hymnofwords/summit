#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll dist(const pair<int, int>& a, const pair<int, int>& b) {          // rounded to an integer
    double dx = a.first - b.first, dy = a.second - b.second;
    return llround(sqrt(dx * dx + dy * dy));
}
ll tourLength(const vector<pair<int, int>>& p, const vector<int>& tour) {
    ll total = 0;
    for (size_t i = 0; i < tour.size(); ++i) total += dist(p[tour[i]], p[tour[(i + 1) % tour.size()]]);
    return total;
}
int main() {
    int n, q;
    cin >> n >> q;
    vector<pair<int, int>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    vector<int> tour(n);
    iota(tour.begin(), tour.end(), 0);
    while (q--) {
        int i, j;
        cin >> i >> j;
        reverse(tour.begin() + i, tour.begin() + j + 1);
        cout << tourLength(p, tour) << "\n";
    }
}
