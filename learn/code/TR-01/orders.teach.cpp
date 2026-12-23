// Three orders of a binary tree, teaching version.
// Input: n, then for node i = 1 .. n its left and right child (0 = none). The root is node 1.
// Output: the preorder, the inorder and the postorder, one per line.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
struct Orders { vector<int> pre, in, post; };

Orders walkAll(int n, const vector<int>& left, const vector<int>& right) {
    Orders o;
    vector<int> stack;
    // preorder: node, then left, then right (push right first so that left is taken first)
    stack = {1};
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        o.pre.push_back(v);
        if (right[v]) stack.push_back(right[v]);
        if (left[v]) stack.push_back(left[v]);
    }
    // inorder: go as far left as possible, then take the node, then move to its right child
    stack.clear();
    int v = 1;
    while (v || !stack.empty()) {
        while (v) { stack.push_back(v); v = left[v]; }
        v = stack.back();
        stack.pop_back();
        o.in.push_back(v);
        v = right[v];
    }
    // postorder: node, right, left read backwards is left, right, node
    stack = {1};
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        o.post.push_back(u);
        if (left[u]) stack.push_back(left[u]);
        if (right[u]) stack.push_back(right[u]);
    }
    reverse(o.post.begin(), o.post.end());
    (void)n;
    return o;
}
// [endregion]

static void print(const vector<int>& a) {
    for (size_t i = 0; i < a.size(); ++i) cout << a[i] << (i + 1 < a.size() ? " " : "\n");
}

int main() {
    int n;
    cin >> n;
    vector<int> left(n + 1, 0), right(n + 1, 0);
    for (int i = 1; i <= n; ++i) cin >> left[i] >> right[i];
    Orders o = walkAll(n, left, right);
    print(o.pre);
    print(o.in);
    print(o.post);
}
