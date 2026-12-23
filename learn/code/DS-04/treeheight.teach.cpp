// treeheight: n distinct keys are inserted, in the given order, into an ordinary binary search tree with no balancing.
// Print the height (number of nodes on the longest path from the root) and the sum of the depths of all nodes (root depth 0).
#include <bits/stdc++.h>
using namespace std;

// [region solve]
struct Node {
    int key;
    int left = -1, right = -1;                         // indices into the node array, -1 means empty
};

struct Bst {
    vector<Node> node;

    // Insert by walking down: smaller keys go left, larger keys go right. Returns the depth of the new node.
    int insert(int key) {
        node.push_back({key});
        int id = (int)node.size() - 1;
        if (id == 0) return 0;
        int cur = 0, depth = 0;
        while (true) {
            ++depth;
            int& next = key < node[cur].key ? node[cur].left : node[cur].right;
            if (next == -1) {
                next = id;
                return depth;
            }
            cur = next;
        }
    }
};

pair<int, long long> shape(const vector<int>& keys) {
    Bst t;
    int height = 0;
    long long total = 0;
    for (int k : keys) {
        int d = t.insert(k);
        height = max(height, d + 1);
        total += d;
    }
    return {height, total};
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    auto [h, s] = shape(a);
    printf("%d %lld\n", h, s);
}
