#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
ll dist(const pair<int, int>& a, const pair<int, int>& b) {          // rounded to an integer
    double dx = a.first - b.first, dy = a.second - b.second;
    return llround(sqrt(dx * dx + dy * dy));
}
ll tourLength(const vector<pair<int, int>>& p, const vector<int>& tour) {
    ll total = 0;
    for (size_t i = 0; i < tour.size(); ++i) total += dist(p[tour[i]], p[tour[(i + 1) % tour.size()]]);
    return total;
}
// simulated annealing over 2-opt moves. Returns a valid tour; it is NOT guaranteed to be optimal
struct Rng {                                                    // small, fast, reproducible
    unsigned long long s = 88172645463325252ULL;
    unsigned long long next() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
    int below(int n) { return next() % n; }
    double unit() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};
vector<int> anneal(const vector<pair<int, int>>& p, int iterations, double hot, double cold) {
    int n = p.size();
    vector<int> tour(n);
    iota(tour.begin(), tour.end(), 0);
    ll current = tourLength(p, tour), best = current;
    vector<int> bestTour = tour;
    Rng rng;
    for (int it = 0; it < iterations && n >= 4; ++it) {
        double temperature = hot * pow(cold / hot, (double)it / iterations);   // geometric cooling
        int i = 1 + rng.below(n - 1), j = 1 + rng.below(n - 1);
        if (i > j) swap(i, j);
        if (i == j || (i == 1 && j == n - 1)) continue;
        int a = tour[i - 1], b = tour[i], c = tour[j], d = tour[(j + 1) % n];
        ll delta = dist(p[a], p[c]) + dist(p[b], p[d]) - dist(p[a], p[b]) - dist(p[c], p[d]);
        if (delta <= 0 || rng.unit() < exp(-delta / temperature)) {
            reverse(tour.begin() + i, tour.begin() + j + 1);
            current += delta;
            if (current < best) best = current, bestTour = tour;
        }
    }
    return bestTour;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    vector<int> start(n);
    iota(start.begin(), start.end(), 0);
    vector<int> tour = anneal(p, 4000, 50.0, 0.5), sorted = tour;
    sort(sorted.begin(), sorted.end());
    bool ok = sorted == start && tourLength(p, tour) <= tourLength(p, start);   // validity, not optimality
    cout << (ok ? "VALID" : "BROKEN") << "\n";
}
