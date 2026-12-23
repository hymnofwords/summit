#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region ribbon]
// the line 0..n-1 as blocks of one colour: key = first cell of a block, value = its colour
struct Ribbon {
    map<ll, int> block;
    map<int, ll> cells;                               // colour -> number of cells
    explicit Ribbon(ll n) { block[0] = 0, block[n] = -1, cells[0] = n; }   // key n is a guard
    // make sure that a block starts at p
    map<ll, int>::iterator split(ll p) {
        auto it = block.lower_bound(p);
        if (it != block.end() && it->first == p) return it;
        --it;                                         // the block that contains p
        return block.emplace(p, it->second).first;
    }
    // paint cells l..r-1
    void paint(ll l, ll r, int colour) {
        auto last = split(r), first = split(l);
        for (auto it = first; it != last; ++it) cells[it->second] -= next(it)->first - it->first;
        block.erase(first, last);
        block[l] = colour;
        cells[colour] += r - l;
    }
    int colourAt(ll p) const { return prev(block.upper_bound(p))->second; }
};
// [endregion]
// [region taken]
// disjoint taken intervals [l, r): key = l, value = r; touching ones are merged
struct Taken {
    map<ll, ll> end;
    void take(ll l, ll r) {
        auto it = end.upper_bound(l);
        if (it != end.begin() && prev(it)->second >= l) --it;   // the one before reaches l
        while (it != end.end() && it->first <= r) {
            l = min(l, it->first), r = max(r, it->second);
            it = end.erase(it);
        }
        end[l] = r;
    }
    // first free position at or after x
    ll firstFree(ll x) const {
        auto it = end.upper_bound(x);
        return it != end.begin() && prev(it)->second > x ? prev(it)->second : x;
    }
};
// [endregion]
int main() {
    ll n;
    int q;
    cin >> n >> q;
    Ribbon ribbon(n);
    Taken taken;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            ll l, r;
            int c;
            cin >> l >> r >> c;
            ribbon.paint(l, r, c);
            if (c == 0) taken.take(l, r);             // a second game on the same input
        } else if (type == 2) {
            int c;
            cin >> c;
            cout << ribbon.cells[c] << "\n";
        } else {
            ll p;
            cin >> p;
            cout << ribbon.colourAt(p) << " " << taken.firstFree(p) << "\n";
        }
    }
}
