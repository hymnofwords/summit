#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// an array whose every update makes a new version, and old versions can still be read
struct VersionedArray {
    struct Node { int left = 0, right = 0; ll value = 0; };
    int n;
    vector<Node> t;
    vector<int> root;
    explicit VersionedArray(const vector<ll>& a) : n(a.size()) { root.push_back(build(a, 0, n - 1)); }
    int build(const vector<ll>& a, int l, int r) {
        int node = t.size();
        t.push_back({});
        if (l == r) t[node].value = a[l];
        else {
            int mid = (l + r) / 2;
            int lc = build(a, l, mid), rc = build(a, mid + 1, r);
            t[node].left = lc, t[node].right = rc;
        }
        return node;
    }
    int set(int old, int l, int r, int pos, ll value) {
        int node = t.size();
        t.push_back(t[old]);
        if (l == r) t[node].value = value;
        else {
            int mid = (l + r) / 2;
            if (pos <= mid) { int c = set(t[old].left, l, mid, pos, value); t[node].left = c; }
            else { int c = set(t[old].right, mid + 1, r, pos, value); t[node].right = c; }
        }
        return node;
    }
    void write(int version, int pos, ll value) { root.push_back(set(root[version], 0, n - 1, pos, value)); }
    ll read(int version, int pos) const {
        int node = root[version], l = 0, r = n - 1;
        while (l < r) {
            int mid = (l + r) / 2;
            if (pos <= mid) node = t[node].left, r = mid;
            else node = t[node].right, l = mid + 1;
        }
        return t[node].value;
    }
};
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    VersionedArray arr(a);
    while (q--) {
        int type, v, pos;
        cin >> type >> v >> pos;
        if (type == 1) {
            ll value;
            cin >> value;
            arr.write(v, pos - 1, value);
        } else cout << arr.read(v, pos - 1) << "\n";
    }
}
