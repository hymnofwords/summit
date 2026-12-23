#include <bits/stdc++.h>
using namespace std;
// Height (in nodes) of an ordinary binary search tree built from the same 15 keys in different orders, and of a balanced AVL tree.
struct Node { int key, l = -1, r = -1; };
int insertKey(vector<Node>& t, int root, int key) {
    t.push_back({key});
    int id = (int)t.size() - 1;
    if (root == -1) return id;
    int cur = root;
    while (true) {
        int& nx = key < t[cur].key ? t[cur].l : t[cur].r;
        if (nx == -1) { nx = id; return root; }
        cur = nx;
    }
}
int height(const vector<Node>& t, int v) { return v == -1 ? 0 : 1 + max(height(t, t[v].l), height(t, t[v].r)); }
int plainHeight(const vector<int>& order) {
    vector<Node> t;
    int root = -1;
    for (int k : order) root = insertKey(t, root, k);
    return height(t, root);
}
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
};
int avlHeight(const vector<int>& order) {
    Avl a;
    int root = -1;
    for (int k : order) root = a.insert(root, k);
    return a.ht(root);
}
string join(const vector<int>& v) {
    string s;
    for (size_t i = 0; i < v.size(); ++i) s += to_string(v[i]) + (i + 1 < v.size() ? " " : "");
    return s;
}
int main() {
    vector<int> sorted(15), reversed(15), median = {8, 4, 12, 2, 6, 10, 14, 1, 3, 5, 7, 9, 11, 13, 15}, mixed = {8, 3, 12, 1, 5, 10, 14, 2, 4, 6, 9, 11, 13, 15, 7};
    vector<int> zigzag = {1, 15, 2, 14, 3, 13, 4, 12, 5, 11, 6, 10, 7, 9, 8};
    iota(sorted.begin(), sorted.end(), 1);
    reversed.assign(sorted.rbegin(), sorted.rend());
    cout << "| insertion order of the keys 1 to 15 | plain BST height | AVL height |\n|---|---:|---:|\n";
    for (auto& [name, order] : vector<pair<string, vector<int>>>{{"increasing 1 2 3 ...", sorted}, {"decreasing 15 14 13 ...", reversed}, {"zigzag 1 15 2 14 ...", zigzag}, {"middle first " + join(median).substr(0, 14) + "...", median}, {"a mixed order " + join(mixed).substr(0, 14) + "...", mixed}})
        cout << "| " << name << " | " << plainHeight(order) << " | " << avlHeight(order) << " |\n";
}
