#include <bits/stdc++.h>
using namespace std;
// Three guests with half-open stays [1,3), [3,5), [5,7). They never meet. Sort the events with leaving first, then with arriving first.
int main() {
    vector<pair<int, int>> stays = {{1, 3}, {3, 5}, {5, 7}};
    for (int leavingFirst = 1; leavingFirst >= 0; --leavingFirst) {
        vector<pair<int, int>> ev;                              // (time, type) with type -1 leaves, +1 arrives
        for (auto [l, r] : stays) { ev.push_back({l, +1}); ev.push_back({r, -1}); }
        sort(ev.begin(), ev.end(), [&](const auto& a, const auto& b) {
            if (a.first != b.first) return a.first < b.first;
            return leavingFirst ? a.second < b.second : a.second > b.second;
        });
        int cur = 0, best = 0;
        for (auto [t, type] : ev) { cur += type; best = max(best, cur); }
        printf("%s at the same time: the counter peaks at %d\n", leavingFirst ? "leaving first  " : "arriving first ", best);
    }
}
