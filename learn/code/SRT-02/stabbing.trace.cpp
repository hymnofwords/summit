#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Intervals [1,4], [3,6], [6,6], [2,9] (closed) and query points 0, 3, 4, 6, 7. Events sorted by (coordinate, kind): starts, queries, ends.
struct Ev { ll x; int kind; int id; string label; };
int main() {
    vector<pair<ll, ll>> iv = {{1, 4}, {3, 6}, {6, 6}, {2, 9}};
    vector<ll> q = {0, 3, 4, 6, 7};
    vector<Ev> ev;
    for (size_t i = 0; i < iv.size(); ++i) {
        string nm(1, char('A' + i));
        ev.push_back({iv[i].first, 0, -1, nm + " starts"});
        ev.push_back({iv[i].second, 2, -1, nm + " ends"});
    }
    for (size_t i = 0; i < q.size(); ++i) ev.push_back({q[i], 1, (int)i, "query " + to_string(i + 1)});
    sort(ev.begin(), ev.end(), [](const Ev& a, const Ev& b) { return a.x != b.x ? a.x < b.x : a.kind < b.kind; });
    cout << "| coordinate | event | open intervals after it | answer |\n|---:|---|---:|---|\n";
    int open = 0;
    for (const Ev& e : ev) {
        string ans = "";
        if (e.kind == 0) ++open;
        else if (e.kind == 2) --open;
        else ans = "answer " + to_string(open);
        cout << "| " << e.x << " | " << e.label << " | " << open << " | " << ans << " |\n";
    }
}
