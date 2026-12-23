// Snippets for DS-06 (disjoint set union). Every region is shown in an article; main() checks them with asserts.
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;

// [region find-plain]
// A forest stored in one array: parent[x] == x means x is the root (the representative) of its set.
struct PlainDSU {
    vector<int> parent;
    explicit PlainDSU(int n) : parent(n + 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) {
        while (parent[x] != x) x = parent[x];               // walk up until the root
        return x;
    }
    void unite(int a, int b) { parent[find(a)] = find(b); } // hang one root under the other
};
// [endregion]

// [region find-compress]
struct CompressDSU {
    vector<int> parent;
    explicit CompressDSU(int n) : parent(n + 1) { iota(parent.begin(), parent.end(), 0); }
    // Recursive version: every node on the path ends up pointing straight at the root.
    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }
    // Iterative version (path halving): each visited node jumps to its grandparent. No recursion, so no stack overflow.
    int findHalving(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
};
// [endregion]

// [region unite-size]
struct SizeDSU {
    vector<int> parent, size;
    explicit SizeDSU(int n) : parent(n + 1), size(n + 1, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;                           // already one set
        if (size[a] < size[b]) swap(a, b);                  // a is the root of the bigger tree
        parent[b] = a;                                      // the smaller tree hangs under the bigger one
        size[a] += size[b];
        return true;
    }
};
// [endregion]

// [region unite-rank]
struct RankDSU {
    vector<int> parent, rnk;                                // rnk is an upper bound for the height of the tree
    explicit RankDSU(int n) : parent(n + 1), rnk(n + 1, 0) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (rnk[a] < rnk[b]) swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b]) ++rnk[a];                     // only equal ranks make the tree one level taller
        return true;
    }
};
// [endregion]

// [region dsu-data]
struct DataDSU {
    vector<int> parent, size;
    vector<long long> sum, lo, hi;                          // data of a set lives at its root
    explicit DataDSU(const vector<long long>& value)
        : parent(value.size()), size(value.size(), 1), sum(value), lo(value), hi(value) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        sum[a] += sum[b];                                   // merge rule for every field: combine the two roots' data
        lo[a] = min(lo[a], lo[b]);
        hi[a] = max(hi[a], hi[b]);
    }
};
// [endregion]

// [region parity]
struct ParityDSU {
    vector<int> parent, size, flip;                         // flip[x]: 0 = same side as parent[x], 1 = opposite
    explicit ParityDSU(int n) : parent(n + 1), size(n + 1, 1), flip(n + 1, 0) { iota(parent.begin(), parent.end(), 0); }
    pair<int, int> find(int x) {                            // {root, side of x relative to the root}
        if (parent[x] == x) return {x, 0};
        auto [root, side] = find(parent[x]);
        flip[x] ^= side;
        parent[x] = root;
        return {root, flip[x]};
    }
    bool separate(int a, int b) {                           // a and b must be on opposite sides; false if impossible
        auto [ra, sa] = find(a);
        auto [rb, sb] = find(b);
        if (ra == rb) return sa != sb;
        if (size[ra] < size[rb]) { swap(ra, rb); swap(sa, sb); }
        parent[rb] = ra;
        flip[rb] = sa ^ sb ^ 1;
        size[ra] += size[rb];
        return true;
    }
};
// [endregion]

// [region weighted]
struct WeightedDSU {
    vector<int> parent, size;
    vector<long long> pot;                                  // pot[x] = value(x) - value(parent[x]); after find, relative to the root
    explicit WeightedDSU(int n) : parent(n + 1), size(n + 1, 1), pot(n + 1, 0) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) {
        if (parent[x] == x) return x;
        int p = parent[x];
        int root = find(p);
        pot[x] += pot[p];                                   // pot[p] was just made relative to the root
        return parent[x] = root;
    }
    // Records value(b) - value(a) = d. Returns false if that contradicts what is already known.
    bool relate(int a, int b, long long d) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return pot[b] - pot[a] == d;
        long long gap = d + pot[a] - pot[b];                // value(rb) - value(ra)
        if (size[ra] < size[rb]) { parent[ra] = rb; pot[ra] = -gap; size[rb] += size[ra]; }
        else { parent[rb] = ra; pot[rb] = gap; size[ra] += size[rb]; }
        return true;
    }
};
// [endregion]

// [region rollback]
struct RollbackDSU {
    vector<int> parent, size;
    vector<pair<int, int>> history;                         // (child root, new root) of every unite, (0, 0) if nothing changed
    explicit RollbackDSU(int n) : parent(n + 1), size(n + 1, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) const {                                 // no path compression, so each change can be reversed
        while (parent[x] != x) x = parent[x];
        return x;
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) { history.push_back({0, 0}); return; }
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        history.push_back({b, a});
    }
    void undo() {
        auto [child, root] = history.back();
        history.pop_back();
        if (child == 0) return;
        parent[child] = child;
        size[root] -= size[child];
    }
};
// [endregion]

int main() {
    PlainDSU p(6);
    p.unite(1, 2); p.unite(2, 3); p.unite(4, 5);
    assert(p.find(1) == p.find(3) && p.find(1) != p.find(4) && p.find(6) == 6);

    CompressDSU c(8);
    for (int i = 1; i < 8; ++i) c.parent[i] = i + 1;        // chain 1 -> 2 -> ... -> 8
    assert(c.find(1) == 8);
    for (int i = 1; i < 8; ++i) assert(c.parent[i] == 8);
    CompressDSU h(8);
    for (int i = 1; i < 8; ++i) h.parent[i] = i + 1;
    assert(h.findHalving(1) == 8);
    assert(h.parent[1] == 3 && h.parent[3] == 5);

    SizeDSU s(7);
    assert(s.unite(1, 2) && s.unite(3, 4) && s.unite(1, 3) && !s.unite(2, 4));
    assert(s.size[s.find(4)] == 4);

    RankDSU r(5);
    r.unite(1, 2); r.unite(3, 4); r.unite(1, 3);
    assert(r.rnk[r.find(1)] == 2 && r.find(2) == r.find(4));

    DataDSU d({0, 5, 2, 9, 1});
    d.unite(1, 2); d.unite(3, 4); d.unite(2, 3);
    int root = d.find(1);
    assert(d.sum[root] == 17 && d.lo[root] == 1 && d.hi[root] == 9 && d.size[root] == 4);

    ParityDSU q(4);
    assert(q.separate(1, 2) && q.separate(2, 3) && q.find(1).second == q.find(3).second);
    assert(!q.separate(1, 3));

    WeightedDSU w(4);
    assert(w.relate(1, 2, 5) && w.relate(2, 3, -2) && w.relate(1, 3, 3) && !w.relate(1, 3, 4));
    w.find(3);
    assert(w.pot[3] - w.pot[1] == 3);

    RollbackDSU b(4);
    b.unite(1, 2); b.unite(3, 4); b.unite(1, 3);
    assert(b.find(2) == b.find(4));
    b.undo();
    assert(b.find(2) != b.find(4) && b.find(1) == b.find(2));
    b.undo(); b.undo();
    assert(b.find(1) != b.find(2));
    puts("snippets ok");
}
