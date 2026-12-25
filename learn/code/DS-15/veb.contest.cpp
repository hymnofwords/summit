#include <bits/stdc++.h>
using namespace std;

// A set of integers in [0, 2^bits). Blocks of 64 keys or fewer are one machine word.
struct VEB {
    int bits, low;
    uint64_t word = 0;                 // used when bits <= 6
    int mn = -1, mx = -1;              // used when bits > 6; mn is not stored below
    unique_ptr<VEB> summary;
    vector<unique_ptr<VEB>> cluster;
    VEB(int b) : bits(b), low(b / 2) {
        if (bits > 6) cluster.resize(size_t(1) << (bits - low));
    }
    bool empty() const { return bits <= 6 ? word == 0 : mn < 0; }
    int minimum() const { return bits <= 6 ? (word ? __builtin_ctzll(word) : -1) : mn; }
    int maximum() const { return bits <= 6 ? (word ? 63 - __builtin_clzll(word) : -1) : mx; }
    bool contains(int x) const {
        if (bits <= 6) return word >> x & 1;
        if (x == mn || x == mx) return true;
        const VEB* c = cluster[x >> low].get();
        return c && c->contains(x & ((1 << low) - 1));
    }
    void insert(int x) {
        if (bits <= 6) { word |= 1ULL << x; return; }
        if (contains(x)) return;
        if (mn < 0) { mn = mx = x; return; }
        if (x < mn) swap(x, mn);       // the old minimum moves down
        if (x > mx) mx = x;
        int h = x >> low, l = x & ((1 << low) - 1);
        if (!cluster[h]) cluster[h] = make_unique<VEB>(low);
        if (cluster[h]->empty()) {     // only this call does real work in the summary
            if (!summary) summary = make_unique<VEB>(bits - low);
            summary->insert(h);
        }
        cluster[h]->insert(l);
    }
    void erase(int x) {
        if (bits <= 6) { word &= ~(1ULL << x); return; }
        if (!contains(x)) return;
        if (mn == mx) { mn = mx = -1; return; }
        if (x == mn) {                 // pull the next key up to be the minimum
            int h = summary->minimum();
            x = mn = (h << low) | cluster[h]->minimum();
        }
        int h = x >> low;
        cluster[h]->erase(x & ((1 << low) - 1));
        if (cluster[h]->empty()) summary->erase(h);
        if (x == mx) {
            if (!summary || summary->empty()) mx = mn;
            else { int t = summary->maximum(); mx = (t << low) | cluster[t]->maximum(); }
        }
    }
    int successor(int x) const {       // smallest key > x, or -1
        if (bits <= 6) {
            uint64_t rest = x >= 63 ? 0 : word & (~0ULL << (x + 1));
            return rest ? __builtin_ctzll(rest) : -1;
        }
        if (mn >= 0 && x < mn) return mn;
        int h = x >> low, l = x & ((1 << low) - 1);
        const VEB* c = cluster[h].get();
        if (c && !c->empty() && l < c->maximum()) return (h << low) | c->successor(l);
        int t = summary ? summary->successor(h) : -1;
        return t < 0 ? -1 : (t << low) | cluster[t]->minimum();
    }
};

int main() {
    int bits, q;
    cin >> bits >> q;
    VEB s(bits);
    while (q--) {
        char op; int x;
        cin >> op >> x;
        if (op == '+') s.insert(x);
        else if (op == '-') s.erase(x);
        else if (op == '?') cout << s.contains(x) << '\n';
        else cout << s.successor(x) << '\n';
    }
}
