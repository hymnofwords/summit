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
// k-th smallest in a[l..r]: one tree per prefix, counting values by rank; the answer is found by subtracting two of them
struct KthSmallest {
    vector<ll> values;
    Persistent st;
    vector<int> root;
    static vector<ll> sorted(vector<ll> v) {
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        return v;
    }
    explicit KthSmallest(const vector<ll>& a) : values(sorted(a)), st(values.size()), root{0} {
        for (ll x : a) root.push_back(st.add(root.back(), lower_bound(values.begin(), values.end(), x) - values.begin(), 1));
    }
    ll query(int l, int r, int k) const {                      // 0-based, inclusive; k from 1
        int lo = root[l], hi = root[r + 1], from = 0, to = st.n - 1;
        while (from < to) {
            int mid = (from + to) / 2;
            ll inLeft = st.t[st.t[hi].left].sum - st.t[st.t[lo].left].sum;
            if (k <= inLeft) lo = st.t[lo].left, hi = st.t[hi].left, to = mid;
            else k -= inLeft, lo = st.t[lo].right, hi = st.t[hi].right, from = mid + 1;
        }
        return values[from];
    }
};
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    KthSmallest ks(a);
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        cout << ks.query(l - 1, r - 1, k) << "\n";
    }
}
