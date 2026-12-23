// Change the root, teaching version.
// Input: n, r, then p_2 .. p_n: the parent of every node when the tree is rooted at node 1.
// Output: the parent of every node except r when the same tree is rooted at node r, in node order.
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
vector<int> rerooted(vector<int> parent, int r) {         // parent[1] = 0, 1-indexed
    int child = r, up = parent[r];
    parent[r] = 0;                                         // the new root has no parent
    while (up != 0) {                                      // walk up to the old root and turn each edge round
        int next = parent[up];
        parent[up] = child;
        child = up;
        up = next;
    }
    return parent;
}
// [endregion]

int main() {
    int n, r;
    cin >> n >> r;
    vector<int> parent(n + 1, 0);
    for (int v = 2; v <= n; ++v) cin >> parent[v];
    vector<int> now = rerooted(parent, r);
    bool first = true;
    for (int v = 1; v <= n; ++v) {
        if (v == r) continue;
        cout << (first ? "" : " ") << now[v];
        first = false;
    }
    cout << "\n";
}
