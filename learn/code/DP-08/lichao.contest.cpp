#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Line {
    ll m, b;
    ll at(ll x) const { return m * x + b; }
};
const Line NONE{0, LLONG_MAX};
// minimum over lines at integer points lo..hi, any order of insertion and query
struct LiChao {
    ll lo, hi;
    vector<Line> t;
    LiChao(ll l, ll h) : lo(l), hi(h), t(4 * (h - l + 1), NONE) {}
    static ll value(const Line& f, ll x) { return f.b == LLONG_MAX ? LLONG_MAX : f.at(x); }
    void add(Line f) { add(1, lo, hi, f); }
    void add(int node, ll l, ll r, Line f) {
        ll mid = l + (r - l) / 2;
        if (value(f, mid) < value(t[node], mid)) swap(f, t[node]);    // keep the winner at the middle
        if (l == r) return;
        if (value(f, l) < value(t[node], l)) add(2 * node, l, mid, f);
        else if (value(f, r) < value(t[node], r)) add(2 * node + 1, mid + 1, r, f);
    }
    ll query(ll x) const {
        ll best = LLONG_MAX, l = lo, r = hi;
        for (int node = 1;;) {
            best = min(best, value(t[node], x));
            if (l == r) return best;
            ll mid = l + (r - l) / 2;
            if (x <= mid) node = 2 * node, r = mid;
            else node = 2 * node + 1, l = mid + 1;
        }
    }
};
// [endregion]
int main() {
    int q;
    cin >> q;
    LiChao tree(-1000000, 1000000);
    bool any = false;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            ll m, b;
            cin >> m >> b;
            tree.add({m, b});
            any = true;
        } else {
            ll x;
            cin >> x;
            if (any) cout << tree.query(x) << "\n";
            else cout << "EMPTY\n";
        }
    }
}
