#include <bits/stdc++.h>
using namespace std;
// For 5000 random sets of events, how often does each greedy order reach the best possible count?
typedef pair<int, int> E;
int run(vector<E> ev, int mode) {
    if (mode == 0) sort(ev.begin(), ev.end(), [](const E& a, const E& b) { return a.second - a.first < b.second - b.first; });
    else if (mode == 1) sort(ev.begin(), ev.end());
    else sort(ev.begin(), ev.end(), [](const E& a, const E& b) { return a.second != b.second ? a.second < b.second : a.first < b.first; });
    int c = 0, last = INT_MIN;
    for (auto [s, e] : ev) if (s >= last) { ++c; last = e; }
    return c;
}
int best(const vector<E>& ev) {
    int n = (int)ev.size(), top = 0;
    for (int m = 0; m < (1 << n); ++m) {
        vector<E> pick;
        for (int i = 0; i < n; ++i) if (m >> i & 1) pick.push_back(ev[i]);
        sort(pick.begin(), pick.end());
        bool ok = true;
        for (size_t i = 0; i + 1 < pick.size(); ++i) ok = ok && pick[i].second <= pick[i + 1].first;
        if (ok) top = max(top, (int)pick.size());
    }
    return top;
}
int main() {
    mt19937 rng(2027);
    int games = 5000, hit[3] = {0, 0, 0};
    for (int g = 0; g < games; ++g) {
        int n = 3 + rng() % 5;
        vector<E> ev;
        for (int i = 0; i < n; ++i) { int s = rng() % 12; ev.push_back({s, s + 1 + (int)(rng() % 8)}); }
        int opt = best(ev);
        for (int m = 0; m < 3; ++m) hit[m] += run(ev, m) == opt;
    }
    printf("random sets of events: %d\n", games);
    printf("shortest event first:    best count in %d sets\n", hit[0]);
    printf("earliest start first:    best count in %d sets\n", hit[1]);
    printf("earliest end first:      best count in %d sets\n", hit[2]);
}
