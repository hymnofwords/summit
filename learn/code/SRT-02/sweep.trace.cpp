#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Five guests stay during the half-open intervals A [2,7), B [4,9), C [6,8), D [1,3), E [8,10). Events are sorted by (time, type) with leaving first.
struct Ev { ll time; int type; char who; };
int main() {
    vector<tuple<char, ll, ll>> g = {{'A', 2, 7}, {'B', 4, 9}, {'C', 6, 8}, {'D', 1, 3}, {'E', 8, 10}};
    vector<Ev> ev;
    for (auto [c, l, r] : g) { ev.push_back({l, +1, c}); ev.push_back({r, -1, c}); }
    sort(ev.begin(), ev.end(), [](const Ev& a, const Ev& b) { return a.time != b.time ? a.time < b.time : a.type < b.type; });
    cout << "| step | time | event | counter after | best so far |\n|---:|---:|---|---:|---:|\n";
    int cur = 0, best = 0, step = 0;
    for (const Ev& e : ev) {
        cur += e.type;
        best = max(best, cur);
        cout << "| " << ++step << " | " << e.time << " | " << e.who << (e.type > 0 ? " arrives" : " leaves") << " | " << cur << " | " << best << " |\n";
    }
}
