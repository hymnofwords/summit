#pragma once
#include <algorithm>
#include <vector>

// [region add]
// Versions of an array under range add and range sum. Tags stay where they land.
struct PersistAdd {
    struct Node {
        long long sum = 0, add = 0;   // sum already includes this node's own add
        int left = 0, right = 0;
    };
    int n;
    std::vector<Node> t;
    explicit PersistAdd(const std::vector<long long>& a) : n(static_cast<int>(a.size())), t(1) {}

    int build(int lo, int hi, const std::vector<long long>& a) {
        int k = static_cast<int>(t.size());
        t.push_back({});
        if (lo == hi) {
            t[k].sum = a[lo];
            return k;
        }
        int mid = (lo + hi) / 2;
        int l = build(lo, mid, a);
        int r = build(mid + 1, hi, a);
        t[k] = {t[l].sum + t[r].sum, 0, l, r};
        return k;
    }
    int add(int old, int l, int r, long long x) { return add(old, 0, n - 1, l, r, x); }
    int add(int old, int lo, int hi, int l, int r, long long x) {
        if (r < lo || hi < l) return old;                 // untouched: share it
        int k = static_cast<int>(t.size());
        t.push_back(Node(t[old]));                        // copy first, then change the copy
        t[k].sum += x * (std::min(r, hi) - std::max(l, lo) + 1);
        if (l <= lo && hi <= r) {
            t[k].add += x;                                // the tag is permanent
            return k;
        }
        int mid = (lo + hi) / 2;
        int a = add(t[k].left, lo, mid, l, r, x);
        int b = add(t[k].right, mid + 1, hi, l, r, x);
        t[k].left = a;
        t[k].right = b;
        return k;
    }
    long long sum(int root, int l, int r) const { return sum(root, 0, n - 1, l, r, 0); }
    long long sum(int k, int lo, int hi, int l, int r, long long above) const {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return t[k].sum + above * (hi - lo + 1);
        int mid = (lo + hi) / 2;
        above += t[k].add;                                // collect on the way down
        return sum(t[k].left, lo, mid, l, r, above) + sum(t[k].right, mid + 1, hi, l, r, above);
    }
};
// [endregion]

// [region assign]
// Versions under range assign and range sum. Pushing a tag copies the children first.
struct PersistAssign {
    struct Node {
        long long sum = 0, value = 0;
        bool has = false;                 // true: the whole block equals value
        int left = 0, right = 0;
    };
    int n;
    std::vector<Node> t;
    explicit PersistAssign(const std::vector<long long>& a) : n(static_cast<int>(a.size())), t(1) {}

    int build(int lo, int hi, const std::vector<long long>& a) {
        int k = static_cast<int>(t.size());
        t.push_back({});
        if (lo == hi) {
            t[k].sum = a[lo];
            return k;
        }
        int mid = (lo + hi) / 2;
        int l = build(lo, mid, a);
        int r = build(mid + 1, hi, a);
        t[k] = {t[l].sum + t[r].sum, 0, false, l, r};
        return k;
    }
    int clone(int old) {
        Node copy = t[old];               // take a copy before the array can move
        t.push_back(copy);
        return static_cast<int>(t.size()) - 1;
    }
    int stamp(int old, int lo, int hi, long long v) {   // a new node: the whole block equals v
        int k = clone(old);
        t[k].sum = v * (hi - lo + 1);
        t[k].value = v;
        t[k].has = true;
        return k;
    }
    int assign(int old, int l, int r, long long v) { return assign(old, 0, n - 1, l, r, v); }
    int assign(int old, int lo, int hi, int l, int r, long long v) {
        if (r < lo || hi < l) return old;
        if (l <= lo && hi <= r) return stamp(old, lo, hi, v);
        int k = clone(old);
        int mid = (lo + hi) / 2;
        int a = t[k].left, b = t[k].right;
        if (t[k].has) {                   // push down into fresh copies, never into shared nodes
            a = stamp(a, lo, mid, t[k].value);
            b = stamp(b, mid + 1, hi, t[k].value);
            t[k].has = false;
        }
        a = assign(a, lo, mid, l, r, v);
        b = assign(b, mid + 1, hi, l, r, v);
        t[k].left = a;
        t[k].right = b;
        t[k].sum = t[a].sum + t[b].sum;
        return k;
    }
    long long sum(int root, int l, int r) const { return sum(root, 0, n - 1, l, r); }
    long long sum(int k, int lo, int hi, int l, int r) const {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return t[k].sum;
        if (t[k].has) return t[k].value * (std::min(r, hi) - std::max(l, lo) + 1);  // no push on read
        int mid = (lo + hi) / 2;
        return sum(t[k].left, lo, mid, l, r) + sum(t[k].right, mid + 1, hi, l, r);
    }
};
// [endregion]
