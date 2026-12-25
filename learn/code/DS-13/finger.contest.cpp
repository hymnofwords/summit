#include <bits/stdc++.h>
using namespace std;

// A persistent 2-3 finger tree: push at either end, and read the k-th item.
struct Node {                          // a leaf, or 2 to 3 nodes of the level below
    int size = 1, value = 0;
    vector<shared_ptr<const Node>> kids;
};
using N = shared_ptr<const Node>;
struct Tree;
using T = shared_ptr<const Tree>;      // nullptr is the empty tree
struct Tree {
    int size;
    vector<N> front, back;             // the "fingers": 1 to 4 nodes each
    T middle;                          // a finger tree of bigger nodes
};

N leaf(int v) { auto n = make_shared<Node>(); n->value = v; return n; }
N group(vector<N> kids) {
    auto n = make_shared<Node>();
    n->size = 0;
    for (auto& k : kids) n->size += k->size;
    n->kids = move(kids);
    return n;
}
T make(vector<N> f, T m, vector<N> b) {
    int s = m ? m->size : 0;
    for (auto& x : f) s += x->size;
    for (auto& x : b) s += x->size;
    return make_shared<Tree>(Tree{s, move(f), move(b), move(m)});
}
// A tree with a single node keeps it in front, with back empty.
T pushFront(const T& t, N x) {
    if (!t) return make({x}, nullptr, {});
    if (t->back.empty()) return make({x}, nullptr, {t->front[0]});
    if (t->front.size() < 4) {
        vector<N> f{x};
        f.insert(f.end(), t->front.begin(), t->front.end());
        return make(move(f), t->middle, t->back);
    }
    N three = group({t->front[1], t->front[2], t->front[3]});
    return make({x, t->front[0]}, pushFront(t->middle, three), t->back);
}
T pushBack(const T& t, N x) {
    if (!t) return make({x}, nullptr, {});
    if (t->back.empty()) return make(t->front, nullptr, {x});
    if (t->back.size() < 4) {
        vector<N> b = t->back;
        b.push_back(x);
        return make(t->front, t->middle, move(b));
    }
    N three = group({t->back[0], t->back[1], t->back[2]});
    return make(t->front, pushBack(t->middle, three), {t->back[3], x});
}
int inside(const Node* n, int k) {
    while (!n->kids.empty())
        for (auto& c : n->kids) {
            if (k < c->size) { n = c.get(); break; }
            k -= c->size;
        }
    return n->value;
}
int get(const Tree* t, int k) {        // 0 <= k < t->size
    for (auto& x : t->front) {
        if (k < x->size) return inside(x.get(), k);
        k -= x->size;
    }
    if (t->middle) {
        if (k < t->middle->size) return get(t->middle.get(), k);
        k -= t->middle->size;
    }
    for (auto& x : t->back) {
        if (k < x->size) return inside(x.get(), k);
        k -= x->size;
    }
    return -1;
}

int main() {
    int q;
    cin >> q;
    vector<T> version{nullptr};
    while (q--) {
        char op; int v, x;
        cin >> op >> v >> x;           // act on version v
        if (op == 'f') version.push_back(pushFront(version[v], leaf(x)));
        else if (op == 'b') version.push_back(pushBack(version[v], leaf(x)));
        else cout << get(version[v].get(), x) << '\n';
    }
}
