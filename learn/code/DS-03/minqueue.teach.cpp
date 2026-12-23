// minqueue: q commands on a queue of numbers. "1 x" adds x at the back, "2" removes the front (nothing happens if the
// queue is empty), "3" prints the smallest number in the queue, or -1 if it is empty.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct MinStack {
    vector<pair<ll, ll>> items;                              // {value, smallest from the bottom up to here}
    bool empty() const { return items.empty(); }
    void push(ll x) { items.push_back({x, items.empty() ? x : min(x, items.back().second)}); }
    ll pop() { ll x = items.back().first; items.pop_back(); return x; }
    ll smallest() const { return items.back().second; }
};
int main() {
    int q;
    scanf("%d", &q);
    MinStack in, out;                                        // new items go in `in`; items leave from `out`
    while (q--) {
        int t;
        scanf("%d", &t);
        if (t == 1) {
            ll x;
            scanf("%lld", &x);
            in.push(x);
        } else if (t == 2) {
            if (out.empty()) while (!in.empty()) out.push(in.pop());     // reverse the order once, when needed
            if (!out.empty()) out.pop();
        } else {
            if (in.empty() && out.empty()) puts("-1");
            else if (in.empty()) printf("%lld\n", out.smallest());
            else if (out.empty()) printf("%lld\n", in.smallest());
            else printf("%lld\n", min(in.smallest(), out.smallest()));
        }
    }
}
