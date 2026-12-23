// Brute force: full game tree on the actual list of cards.
#include <bits/stdc++.h>
using namespace std;
long long play(deque<long long> d) {      // best (mover - other) from here
    if (d.empty()) return 0;
    long long best = LLONG_MIN;
    for (int side = 0; side < 2; ++side)
        for (int take = 1; take <= 2 && take <= (int)d.size(); ++take) {
            deque<long long> e = d;
            long long got = 0;
            for (int i = 0; i < take; ++i) {
                if (side == 0) { got += e.front(); e.pop_front(); }
                else { got += e.back(); e.pop_back(); }
            }
            best = max(best, got - play(e));
        }
    return best;
}
int main() {
    int n;
    cin >> n;
    deque<long long> d(n);
    for (auto& x : d) cin >> x;
    cout << play(d) << "\n";
}
