// stabbing: n closed intervals [l, r] and q query points. For every query print how many intervals contain the point.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
// One sweep over everything sorted by coordinate. At the same coordinate the order must be: starts, then queries, then ends,
// because a closed interval contains both of its ends.
struct Event {
    long long x;
    int kind;                                                 // 0 = interval starts, 1 = query, 2 = interval ends
    int id;                                                   // query number (only used when kind is 1)
};

vector<int> stabbingCounts(const vector<pair<long long, long long>>& iv, const vector<long long>& points) {
    vector<Event> ev;
    for (auto [l, r] : iv) {
        ev.push_back({l, 0, -1});
        ev.push_back({r, 2, -1});
    }
    for (int i = 0; i < (int)points.size(); ++i) ev.push_back({points[i], 1, i});
    sort(ev.begin(), ev.end(), [](const Event& a, const Event& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.kind < b.kind;
    });
    vector<int> answer(points.size());
    int open = 0;
    for (const Event& e : ev) {
        if (e.kind == 0) ++open;
        else if (e.kind == 2) --open;
        else answer[e.id] = open;
    }
    return answer;
}
// [endregion]

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<pair<long long, long long>> iv(n);
    for (auto& [l, r] : iv) scanf("%lld %lld", &l, &r);
    vector<long long> p(q);
    for (auto& x : p) scanf("%lld", &x);
    for (int c : stabbingCounts(iv, p)) printf("%d\n", c);
}
