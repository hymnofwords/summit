#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// For random sets of 3 to 6 jobs (duration 1..6, due 0..15): which sorting key reaches the best value of each goal?
// Goal 1: smallest sum of finishing times. Goal 2: smallest largest lateness.
int main() {
    mt19937_64 rng(2027);
    int sets = 5000, win[3][2] = {{0, 0}, {0, 0}, {0, 0}};          // key (shortest, earliest due, least slack) x goal
    auto sumFinish = [](const vector<pair<int, int>>& o) { ll c = 0, s = 0; for (auto [t, d] : o) { c += t; s += c; } return s; };
    auto worstLate = [](const vector<pair<int, int>>& o) { ll c = 0, w = 0; for (auto [t, d] : o) { c += t; w = max(w, max(0LL, c - d)); } return w; };
    for (int s = 0; s < sets; ++s) {
        int n = 3 + rng() % 4;
        vector<pair<int, int>> v;
        for (int i = 0; i < n; ++i) v.push_back({1 + (int)(rng() % 6), (int)(rng() % 16)});
        auto p = v;
        sort(p.begin(), p.end());
        ll best1 = LLONG_MAX, best2 = LLONG_MAX;
        do { best1 = min(best1, sumFinish(p)); best2 = min(best2, worstLate(p)); } while (next_permutation(p.begin(), p.end()));
        vector<function<bool(const pair<int, int>&, const pair<int, int>&)>> keys = {
            [](const auto& a, const auto& b) { return a.first < b.first; },
            [](const auto& a, const auto& b) { return a.second < b.second; },
            [](const auto& a, const auto& b) { return a.second - a.first < b.second - b.first; }};
        for (int k = 0; k < 3; ++k) {
            auto q = v;
            stable_sort(q.begin(), q.end(), keys[k]);
            win[k][0] += sumFinish(q) == best1;
            win[k][1] += worstLate(q) == best2;
        }
    }
    const char* names[3] = {"shortest first", "earliest due first", "least slack first (due minus duration)"};
    printf("random job sets: %d\n\n", sets);
    printf("%-42s %-26s %s\n", "sorting key", "best for sum of finishes", "best for largest lateness");
    for (int k = 0; k < 3; ++k) printf("%-42s %-26d %d\n", names[k], win[k][0], win[k][1]);
}
