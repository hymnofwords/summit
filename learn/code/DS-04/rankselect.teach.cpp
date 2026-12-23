// rankselect: n distinct keys and q queries. "K k": print the k-th smallest key (1 <= k <= n). "R x": print how many keys are smaller than x.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
// A balanced binary search tree over the sorted keys, built by taking the middle key as the root.
// size[v] counts the keys in the subtree of v, so the k-th smallest and the rank can be found by one walk down.
struct Tree {
    vector<int> key, left, right, size;

    int build(const vector<int>& sorted, int lo, int hi) {   // sorted[lo..hi), returns the root index or -1
        if (lo >= hi) return -1;
        int mid = (lo + hi) / 2;
        int id = (int)key.size();
        key.push_back(sorted[mid]);
        left.push_back(-1);
        right.push_back(-1);
        size.push_back(hi - lo);
        int l = build(sorted, lo, mid);
        int r = build(sorted, mid + 1, hi);
        left[id] = l;
        right[id] = r;
        return id;
    }

    int kth(int root, int k) const {                   // k from 1
        int v = root;
        while (true) {
            int leftSize = left[v] == -1 ? 0 : size[left[v]];
            if (k <= leftSize) v = left[v];
            else if (k == leftSize + 1) return key[v];
            else { k -= leftSize + 1; v = right[v]; }
        }
    }

    int countLess(int root, int x) const {
        int v = root, count = 0;
        while (v != -1) {
            if (key[v] < x) {                          // v and everything to its left are smaller than x
                count += 1 + (left[v] == -1 ? 0 : size[left[v]]);
                v = right[v];
            } else {
                v = left[v];
            }
        }
        return count;
    }
};
// [endregion]

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    sort(a.begin(), a.end());
    Tree t;
    int root = t.build(a, 0, n);
    while (q--) {
        char type;
        int v;
        scanf(" %c %d", &type, &v);
        printf("%d\n", type == 'K' ? t.kth(root, v) : t.countLess(root, v));
    }
}
