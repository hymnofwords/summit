#pragma once
#include <utility>
#include <vector>

// [region node]
struct SplaySet {
    struct Node {
        int key = 0, size = 0, parent = 0;
        int child[2] = {0, 0};            // 0 = left, 1 = right, node 0 = "nothing"
        long long sum = 0;                // sum of the keys below, this one included
    };
    std::vector<Node> t{Node{}};
    int root = 0;

    void pull(int x) {
        t[x].size = 1 + t[t[x].child[0]].size + t[t[x].child[1]].size;
        t[x].sum = t[x].key + t[t[x].child[0]].sum + t[t[x].child[1]].sum;
    }
// [endregion]
// [region splay]
    int side(int x) const { return t[t[x].parent].child[1] == x; }

    void rotate(int x) {                  // lift x above its parent, keeping the key order
        int p = t[x].parent, g = t[p].parent, d = side(x);
        int moved = t[x].child[1 - d];    // the subtree that changes owner
        if (g) t[g].child[side(p)] = x;
        t[x].parent = g;
        t[p].child[d] = moved;
        if (moved) t[moved].parent = p;
        t[x].child[1 - d] = p;
        t[p].parent = x;
        pull(p);                          // p is now below x, so p first
        pull(x);
    }

    void splay(int x) {
        while (t[x].parent) {
            int p = t[x].parent;
            if (t[p].parent) rotate(side(x) == side(p) ? p : x);   // zig-zig : zig-zag
            rotate(x);
        }
        root = x;
    }
// [endregion]
// [region search]
    // Walks towards key. Returns a node holding it, or 0. Always splays the last node seen.
    int find(int key) {
        int x = root, last = 0, found = 0;
        while (x && !found) {
            last = x;
            if (key == t[x].key) found = x;
            else x = t[x].child[key > t[x].key];
        }
        if (last) splay(last);
        return found;
    }

    void insert(int key) {                // equal keys are allowed
        int x = root, p = 0, d = 0;
        while (x) {
            p = x;
            d = key >= t[x].key;
            x = t[x].child[d];
        }
        t.push_back(Node{key, 1, p, {0, 0}, key});
        int fresh = static_cast<int>(t.size()) - 1;
        if (p) t[p].child[d] = fresh;
        splay(fresh);                     // the walk up also repairs every size and sum
    }
// [endregion]
// [region erase]
    bool erase(int key) {                 // removes one copy
        int x = find(key);
        if (!x) return false;             // find already splayed the last node seen
        int left = t[x].child[0], right = t[x].child[1];
        if (left) t[left].parent = 0;
        if (right) t[right].parent = 0;
        if (!left) { root = right; return true; }
        int big = left;
        while (t[big].child[1]) big = t[big].child[1];
        splay(big);                       // the largest of the left side has no right child
        t[big].child[1] = right;
        if (right) t[right].parent = big;
        pull(big);
        return true;
    }
// [endregion]
// [region order]
    int count_less(int key) {
        int x = root, last = 0, count = 0;
        while (x) {
            last = x;
            if (t[x].key < key) {
                count += t[t[x].child[0]].size + 1;
                x = t[x].child[1];
            } else {
                x = t[x].child[0];
            }
        }
        if (last) splay(last);
        return count;
    }

    // Sum of the k smallest keys. The caller keeps 0 <= k <= size().
    long long sum_smallest(int k) {
        long long total = 0;
        int x = root, last = 0;
        while (x && k > 0) {
            last = x;
            int left = t[x].child[0];
            if (k <= t[left].size) { x = left; continue; }
            total += t[left].sum + t[x].key;
            k -= t[left].size + 1;
            x = t[x].child[1];
        }
        if (last) splay(last);
        return total;
    }

    int size() const { return t[root].size; }

    // The k-th smallest key, counting from 0. The caller keeps 0 <= k < size().
    int kth(int k) {
        int x = root;
        while (true) {
            int before = t[t[x].child[0]].size;
            if (k < before) x = t[x].child[0];
            else if (k == before) break;
            else { k -= before + 1; x = t[x].child[1]; }
        }
        splay(x);
        return t[x].key;
    }
};
// [endregion]
