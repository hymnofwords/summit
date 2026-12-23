// orderset: a set of distinct integers, starting empty. Operations:
//   I x : insert x if it is absent (print 1) or do nothing (print 0)
//   D x : delete x if present (print 1) or do nothing (print 0)
//   K k : print the k-th smallest (1-based), or -1 if the set has fewer than k elements
//   R x : print how many elements are smaller than x
// This version uses the GNU policy-based tree, which can answer K and R in O(log n).
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

// [region solve]
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> OrderSet;

bool insertValue(OrderSet& s, int x) { return s.insert(x).second; }     // pair<iterator, bool>
bool eraseValue(OrderSet& s, int x) { return s.erase(x) == 1; }         // erase(key) returns the count removed

int kth(const OrderSet& s, int k) {            // k is 1-based
    if (k < 1 || k > (int)s.size()) return -1;
    return *s.find_by_order(k - 1);            // find_by_order counts from 0
}
int smallerThan(const OrderSet& s, int x) { return (int)s.order_of_key(x); }   // x need not be in the set
// [endregion]

int main() {
    int q;
    scanf("%d", &q);
    OrderSet s;
    while (q--) {
        char op;
        int x;
        scanf(" %c %d", &op, &x);
        if (op == 'I') printf("%d\n", insertValue(s, x) ? 1 : 0);
        else if (op == 'D') printf("%d\n", eraseValue(s, x) ? 1 : 0);
        else if (op == 'K') printf("%d\n", kth(s, x));
        else printf("%d\n", smallerThan(s, x));
    }
}
