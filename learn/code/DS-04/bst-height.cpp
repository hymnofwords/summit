#include <bits/stdc++.h>
using namespace std;
// Heights (in nodes) of binary search trees under different insertion orders.
struct Node { int key, l = -1, r = -1; };
int main() {
    auto plain = [](const vector<int>& order) {
        vector<Node> t;
        vector<int> depth;
        int best = 0;
        for (int k : order) {
            t.push_back({k});
            int id = (int)t.size() - 1, d = 0;
            if (id > 0) {
                int cur = 0;
                while (true) {
                    ++d;
                    int& nx = k < t[cur].key ? t[cur].l : t[cur].r;
                    if (nx == -1) { nx = id; break; }
                    cur = nx;
                }
            }
            best = max(best, d + 1);
        }
        return best;
    };
    mt19937 rng(2027);
    vector<int> sorted(3000), shuffled(100000);
    iota(sorted.begin(), sorted.end(), 1);
    iota(shuffled.begin(), shuffled.end(), 1);
    shuffle(shuffled.begin(), shuffled.end(), rng);
    printf("sorted keys 1..3000 into a plain tree:           height %d\n", plain(sorted));
    printf("100000 keys in random order into a plain tree:   height %d  (log2 of 100000 is %.1f)\n", plain(shuffled), log2(100000.0));
    // An AVL tree (rotations after each insert) with the same sorted keys.
    struct Avl {
        vector<int> key, l, r, h;
        int ht(int v) const { return v == -1 ? 0 : h[v]; }
        void fix(int v) { h[v] = 1 + max(ht(l[v]), ht(r[v])); }
        int rotL(int x) { int y = r[x]; r[x] = l[y]; l[y] = x; fix(x); fix(y); return y; }
        int rotR(int y) { int x = l[y]; l[y] = r[x]; r[x] = y; fix(y); fix(x); return x; }
        int insert(int v, int k) {
            if (v == -1) { key.push_back(k); l.push_back(-1); r.push_back(-1); h.push_back(1); return (int)key.size() - 1; }
            if (k < key[v]) l[v] = insert(l[v], k); else r[v] = insert(r[v], k);
            fix(v);
            int bal = ht(l[v]) - ht(r[v]);
            if (bal > 1) { if (ht(l[l[v]]) < ht(r[l[v]])) l[v] = rotL(l[v]); return rotR(v); }
            if (bal < -1) { if (ht(r[r[v]]) < ht(l[r[v]])) r[v] = rotR(r[v]); return rotL(v); }
            return v;
        }
    } avl;
    int root = -1;
    for (int k = 1; k <= 100000; ++k) root = avl.insert(root, k);
    printf("sorted keys 1..100000 into an AVL tree:          height %d\n", avl.ht(root));
}
