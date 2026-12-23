// First shared boss, teaching version.
// Input: n, p_2 .. p_n (parent of each node, root 1), q, then q pairs u v.
// Output: for each pair, the deepest node that is an ancestor of both (a node is its own ancestor).
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
struct Meeting {
    vector<int> parent, mark;
    int stamp = 0;
    explicit Meeting(vector<int> p) : parent(std::move(p)), mark(parent.size(), 0) {}
    int firstShared(int u, int v) {
        ++stamp;                                           // a fresh stamp means no clearing between queries
        for (int x = u; x != 0; x = parent[x]) mark[x] = stamp;
        int x = v;
        while (mark[x] != stamp) x = parent[x];            // climb until we step onto u's chain
        return x;
    }
};
// [endregion]

int main() {
    int n, q;
    cin >> n;
    vector<int> parent(n + 1, 0);
    for (int v = 2; v <= n; ++v) cin >> parent[v];
    Meeting m(parent);
    cin >> q;
    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << m.firstShared(u, v) << "\n";
    }
}
