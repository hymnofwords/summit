#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// every update returns a new root; all older roots stay valid
struct Persistent {
    struct Node { int left = 0, right = 0; ll sum = 0; };
    int n;
    vector<Node> t{Node{}};                                   // node 0 is the empty tree
    explicit Persistent(int size) : n(size) {}
    int add(int root, int pos, ll delta) { return add(root, 0, n - 1, pos, delta); }
    int add(int old, int l, int r, int pos, ll delta) {
        int node = t.size();
        t.push_back(t[old]);                                  // copy one node of the path
        t[node].sum += delta;
        if (l < r) {
            int mid = (l + r) / 2;
            if (pos <= mid) { int c = add(t[old].left, l, mid, pos, delta); t[node].left = c; }
            else { int c = add(t[old].right, mid + 1, r, pos, delta); t[node].right = c; }
        }
        return node;
    }
    ll sum(int node, int a, int b) const { return sum(node, 0, n - 1, a, b); }
    ll sum(int node, int l, int r, int a, int b) const {
        if (!node || b < l || r < a) return 0;
        if (a <= l && r <= b) return t[node].sum;
        int mid = (l + r) / 2;
        return sum(t[node].left, l, mid, a, b) + sum(t[node].right, mid + 1, r, a, b);
    }
};
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    Persistent st(n);
    vector<int> version{0};
    while (q--) {
        int type, v;
        cin >> type >> v;
        if (type == 1) {
            int pos;
            ll delta;
            cin >> pos >> delta;
            version.push_back(st.add(version[v], pos - 1, delta));
        } else {
            int a, b;
            cin >> a >> b;
            cout << st.sum(version[v], a - 1, b - 1) << "\n";
        }
    }
}
