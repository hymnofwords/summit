// Rebuild a binary tree from preorder and inorder, teaching version.
// Input: n, the preorder (distinct labels 1..n), the inorder. Output: the postorder.
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
struct Rebuilder {
    vector<int> pre, where;                                // where[label] = its position in the inorder
    vector<int> post;
    // the subtree has `len` nodes: preorder starts at preLo, inorder starts at inLo
    void build(int preLo, int inLo, int len) {
        if (len == 0) return;
        int root = pre[preLo];
        int leftSize = where[root] - inLo;                 // everything left of the root in the inorder is its left subtree
        build(preLo + 1, inLo, leftSize);
        build(preLo + 1 + leftSize, inLo + leftSize + 1, len - leftSize - 1);
        post.push_back(root);                              // both subtrees are done, now the root
    }
};
// [endregion]

int main() {
    int n;
    cin >> n;
    Rebuilder rb;
    rb.pre.resize(n);
    rb.where.assign(n + 1, 0);
    for (int& x : rb.pre) cin >> x;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        rb.where[x] = i;
    }
    rb.build(0, 0, n);
    for (int i = 0; i < n; ++i) cout << rb.post[i] << (i + 1 < n ? " " : "\n");
}
