// Snippets for TR-01. Each region is shown in an article section; main checks every one on small trees.
#include <bits/stdc++.h>
using namespace std;

// [region is-tree]
// A graph with n nodes is a tree exactly when it has n - 1 edges and every node can be reached from node 1.
bool isTree(int n, const vector<pair<int, int>>& edges) {
    if ((int)edges.size() != n - 1) return false;
    vector<vector<int>> adj(n + 1);
    for (auto [a, b] : edges) { adj[a].push_back(b); adj[b].push_back(a); }
    vector<char> seen(n + 1, 0);
    vector<int> stack = {1};
    seen[1] = 1;
    int reached = 0;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        ++reached;
        for (int w : adj[v])
            if (!seen[w]) { seen[w] = 1; stack.push_back(w); }
    }
    return reached == n;
}
// [endregion]

// [region children-count]
// When the root is node 1, every other node has one neighbour that is its parent: children = degree - 1.
vector<int> childrenCount(int n, const vector<pair<int, int>>& edges) {
    vector<int> degree(n + 1, 0);
    for (auto [a, b] : edges) { ++degree[a]; ++degree[b]; }
    vector<int> children(n + 1, 0);
    for (int v = 1; v <= n; ++v) children[v] = degree[v] - (v != 1);
    return children;
}
// [endregion]

// [region parents]
// Rooting a tree at node 1: a stack search that remembers where each node was reached from.
// A tree has no cycles, so the only neighbour already seen is the parent itself.
vector<int> parentsFrom(int n, const vector<vector<int>>& adj) {
    vector<int> parent(n + 1, 0);                      // 0 means "no parent": the root
    vector<int> stack = {1};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        for (int w : adj[v]) {
            if (w == parent[v]) continue;
            parent[w] = v;
            stack.push_back(w);
        }
    }
    return parent;
}
// [endregion]

// [region reroot]
// Move the root from node 1 to node r: only the nodes on the path from r up to 1 change their parent.
vector<int> rerooted(vector<int> parent, int r) {
    int child = r, up = parent[r];
    parent[r] = 0;
    while (up != 0) {
        int next = parent[up];
        parent[up] = child;                            // the old parent becomes a child of the node below it
        child = up;
        up = next;
    }
    return parent;
}
// [endregion]

// [region climb]
// First shared boss of u and v: mark every ancestor of u (u included), then climb from v until a mark appears.
// stamp must be different for every query so the mark array never needs clearing.
int firstShared(const vector<int>& parent, vector<int>& mark, int stamp, int u, int v) {
    for (int x = u; x != 0; x = parent[x]) mark[x] = stamp;
    int x = v;
    while (mark[x] != stamp) x = parent[x];
    return x;
}
// [endregion]

// [region size-order]
// Depth and subtree size in one pass each, without recursion.
// Pass 1 records nodes in an order where every parent comes before its children.
// Pass 2 walks that order backwards, so each node adds its finished size to its parent.
struct Rooted { vector<int> parent, depth, order; vector<long long> size; };

Rooted rootAtOne(int n, const vector<vector<int>>& adj) {
    Rooted t{vector<int>(n + 1, 0), vector<int>(n + 1, 0), {}, vector<long long>(n + 1, 1)};
    vector<int> stack = {1};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        t.order.push_back(v);
        for (int w : adj[v])
            if (w != t.parent[v]) { t.parent[w] = v; t.depth[w] = t.depth[v] + 1; stack.push_back(w); }
    }
    for (int i = n - 1; i > 0; --i) t.size[t.parent[t.order[i]]] += t.size[t.order[i]];
    return t;
}
// [endregion]

// [region edge-pairs]
// Every edge is used by exactly size * (n - size) pairs of nodes: those with one end on each side of it.
long long sumOfDistances(int n, const Rooted& t) {
    long long total = 0;
    for (int v = 2; v <= n; ++v) total += t.size[v] * (n - t.size[v]);
    return total;
}
// [endregion]

// [region walks]
// The three walks of a binary tree, written with an explicit stack. left[v] and right[v] are 0 when missing.
vector<int> preorder(int root, const vector<int>& left, const vector<int>& right) {
    vector<int> out, stack = {root};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        out.push_back(v);
        if (right[v]) stack.push_back(right[v]);       // pushed first, so it is taken second
        if (left[v]) stack.push_back(left[v]);
    }
    return out;
}

vector<int> inorder(int root, const vector<int>& left, const vector<int>& right) {
    vector<int> out, stack;
    for (int v = root; v || !stack.empty();) {
        while (v) { stack.push_back(v); v = left[v]; } // dive left as far as possible
        v = stack.back();
        stack.pop_back();
        out.push_back(v);                              // nothing is left on the left, so take the node
        v = right[v];
    }
    return out;
}

vector<int> postorder(int root, const vector<int>& left, const vector<int>& right) {
    vector<int> out, stack = {root};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        out.push_back(v);                              // node, right, left ...
        if (left[v]) stack.push_back(left[v]);
        if (right[v]) stack.push_back(right[v]);
    }
    reverse(out.begin(), out.end());                   // ... read backwards is left, right, node
    return out;
}
// [endregion]

// [region rebuild]
// Rebuild a binary tree from its preorder and inorder (distinct labels): the first preorder label is the root,
// and its position in the inorder splits the rest into the left and right subtrees.
struct Rebuilder {
    vector<int> pre, where, post;                      // where[label] = position in the inorder
    void build(int preLo, int inLo, int len) {
        if (len == 0) return;
        int root = pre[preLo];
        int leftSize = where[root] - inLo;
        build(preLo + 1, inLo, leftSize);
        build(preLo + 1 + leftSize, inLo + leftSize + 1, len - leftSize - 1);
        post.push_back(root);
    }
};
// [endregion]

int main() {
    // tree 1: 1-2, 1-3, 2-4, 2-5, 3-6, 3-7
    int n = 7;
    vector<pair<int, int>> edges = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {3, 6}, {3, 7}};
    assert(isTree(n, edges));
    assert(!isTree(n, {{1, 2}, {2, 3}, {3, 1}, {4, 5}, {5, 6}, {6, 7}}));        // n - 1 edges but not connected
    assert(!isTree(4, {{1, 2}, {3, 4}}));                                         // too few edges
    vector<int> children = childrenCount(n, edges);
    assert((children == vector<int>{0, 2, 2, 2, 0, 0, 0, 0}));
    vector<vector<int>> adj(n + 1);
    for (auto [a, b] : edges) { adj[a].push_back(b); adj[b].push_back(a); }
    vector<int> parent = parentsFrom(n, adj);
    assert((parent == vector<int>{0, 0, 1, 1, 2, 2, 3, 3}));
    vector<int> r5 = rerooted(parent, 5);
    assert((r5 == vector<int>{0, 2, 5, 1, 2, 0, 3, 3}));
    vector<int> mark(n + 1, 0);
    assert(firstShared(parent, mark, 1, 4, 5) == 2);
    assert(firstShared(parent, mark, 2, 4, 7) == 1);
    assert(firstShared(parent, mark, 3, 6, 6) == 6);
    assert(firstShared(parent, mark, 4, 2, 5) == 2);
    Rooted t = rootAtOne(n, adj);
    assert(t.size[1] == 7 && t.size[2] == 3 && t.size[4] == 1);
    assert(t.depth[7] == 2);
    assert(sumOfDistances(n, t) == 2 * 12 + 4 * 6);                              // edges above 2 and 3 carry 3*4 pairs; the four leaf edges carry 1*6
    // binary tree of the same shape
    vector<int> L = {0, 2, 4, 6, 0, 0, 0, 0}, R = {0, 3, 5, 7, 0, 0, 0, 0};
    assert((preorder(1, L, R) == vector<int>{1, 2, 4, 5, 3, 6, 7}));
    assert((inorder(1, L, R) == vector<int>{4, 2, 5, 1, 6, 3, 7}));
    assert((postorder(1, L, R) == vector<int>{4, 5, 2, 6, 7, 3, 1}));
    Rebuilder rb;
    rb.pre = {1, 2, 4, 5, 3, 6, 7};
    rb.where.assign(8, 0);
    vector<int> in = {4, 2, 5, 1, 6, 3, 7};
    for (int i = 0; i < 7; ++i) rb.where[in[i]] = i;
    rb.build(0, 0, 7);
    assert((rb.post == vector<int>{4, 5, 2, 6, 7, 3, 1}));
    puts("snippets ok");
}
