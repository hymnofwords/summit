// Reusable pieces from the SRC-07 article, each checked with asserts. Prints "snippets ok".
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

// [region bound-skeleton]
// Branch and bound for a minimisation. "cost" is what has been paid, "optimistic" a number that can only be too small for
// the cost still to pay (a lower bound). The branch is cut when even the optimistic total cannot beat the best known.
template <class State, class Children, class Bound, class Done>
ll branchAndBound(const State& start, ll startCost, Children children, Bound lowerBound, Done isDone) {
    ll best = LLONG_MAX;
    function<void(const State&, ll)> go = [&](const State& s, ll cost) {
        if (isDone(s)) { best = min(best, cost); return; }
        if (cost + lowerBound(s) >= best) return;                    // cannot improve: stop here
        for (auto [next, step] : children(s)) go(next, cost + step);
    };
    go(start, startCost);
    return best;
}
// [endregion]

// [region reach-test]
// Moves on a grid change r + c by exactly one, so after "left" moves you can stand on a cell at distance "dist" only if
// dist <= left and left - dist is even.
bool canReach(int dist, int left) { return dist <= left && (left - dist) % 2 == 0; }
// [endregion]

// [region most-constrained]
// Of several choice points, work on the one with the fewest options: its mistakes show up at once.
// options[i] is the number of ways to settle item i (or -1 when item i is already settled).
int mostConstrained(const vector<int>& options) {
    int pick = -1;
    for (int i = 0; i < (int)options.size(); ++i)
        if (options[i] >= 0 && (pick < 0 || options[i] < options[pick])) pick = i;
    return pick;                                                      // -1 when everything is settled
}
// [endregion]

// [region flood-mask]
// Cells of a grid with width w in a 64-bit mask (bit r * w + c). Everything reachable from "front" through cells of "freeCells".
ull spread(ull front, ull freeCells, int w, ull leftCol, ull rightCol) {
    ull reach = 0;
    while (front) {
        reach |= front;
        ull vertical = 0;                                    // shifting by 64 is undefined; w == 64 means one row
        if (w < 64) vertical = (front << w) | (front >> w);
        ull next = ((front << 1) & ~leftCol) | ((front >> 1) & ~rightCol) | vertical;
        front = next & freeCells & ~reach;
    }
    return reach;
}
// [endregion]

// [region deepening]
// Iterative deepening: "search(limit)" returns -1 when it finds a solution within the limit, otherwise the smallest
// total that went over the limit. The first limit is the estimate, the next ones come from what the last search cut off.
template <class Search>
int deepen(int firstLimit, Search search) {
    for (int limit = firstLimit;;) {
        int r = search(limit);
        if (r == -1) return limit;
        limit = r;
    }
}
// [endregion]

// [region halves]
// Sorted subset sums, built by merging: the sums with the new number are the old list shifted, which is still sorted.
vector<ll> sortedSums(const vector<ll>& a) {
    vector<ll> sums = {0};
    for (ll x : a) {
        vector<ll> shifted(sums.size()), merged(2 * sums.size());
        for (size_t i = 0; i < sums.size(); ++i) shifted[i] = sums[i] + x;
        merge(sums.begin(), sums.end(), shifted.begin(), shifted.end(), merged.begin());
        sums.swap(merged);
    }
    return sums;
}

// One sum from each sorted list, as close to T as possible when added: two pointers, one from each end.
ll closestPair(const vector<ll>& L, const vector<ll>& R, ll T) {
    ll best = LLONG_MAX;
    int j = (int)R.size() - 1;
    for (size_t i = 0; i < L.size(); ++i) {
        while (j > 0 && L[i] + R[j] > T) --j;
        best = min(best, llabs(L[i] + R[j] - T));
        if (j + 1 < (int)R.size()) best = min(best, llabs(L[i] + R[j + 1] - T));
    }
    return best;
}
// [endregion]

int main() {
    // bound-skeleton: cheapest way to pay exactly 7 using steps of 1 (cost 3) and 3 (cost 5), a toy minimisation
    {
        auto children = [](const int& left) { vector<pair<int, ll>> v; if (left >= 1) v.push_back({left - 1, 3}); if (left >= 3) v.push_back({left - 3, 5}); return v; };
        auto bound = [](const int& left) { return (ll)((left + 2) / 3) * 3; };         // each step removes at most 3 and costs at least 3
        auto done = [](const int& left) { return left == 0; };
        assert(branchAndBound<int>(7, 0, children, bound, done) == 13);                // 3 + 3 + 1: cost 5 + 5 + 3
    }
    // reach-test
    assert(canReach(4, 4) && canReach(2, 6) && !canReach(3, 4) && !canReach(5, 3) && canReach(0, 0) && !canReach(0, 3));
    // most-constrained
    assert(mostConstrained({3, -1, 2, 5}) == 2 && mostConstrained({-1, -1}) == -1 && mostConstrained({4, 4}) == 0 && mostConstrained({0, 7}) == 0);
    // flood-mask: 3 by 3 grid, wall in the middle column except the bottom row
    {
        int w = 3;
        ull leftCol = 0b001001001, rightCol = 0b100100100;
        ull blocked = 0b000010000;                      // only the centre is blocked: the other eight cells connect around it
        assert(__builtin_popcountll(spread(1, 0b111111111 & ~blocked, w, leftCol, rightCol)) == 8);
        ull split = 0b000010010;                        // cells 1 and 4 are walls: cell 0 is joined to cell 3 only on that side
        assert(__builtin_popcountll(spread(1, 0b111111111 & ~split, w, leftCol, rightCol)) == 7);
        ull wall = 0b001001010;                         // cells 1, 3 and 6 blocked: cell 0 is cut off
        assert(__builtin_popcountll(spread(1, 0b111111111 & ~wall, w, leftCol, rightCol)) == 1);
    }
    // flood-mask: a single row of 64 cells must never shift by 64
    assert(__builtin_popcountll(spread(1, ~0ULL, 64, 1ULL, 1ULL << 63)) == 64);
    // deepening: smallest limit at which a toy search succeeds
    assert(deepen(2, [](int limit) { return limit >= 9 ? -1 : limit + 3; }) == 11);
    assert(deepen(5, [](int limit) { return limit >= 5 ? -1 : limit + 1; }) == 5);
    // halves
    {
        vector<ll> a = {5, -3, 8, 2, 9, -4, 7};
        size_t h = a.size() / 2;
        auto L = sortedSums(vector<ll>(a.begin(), a.begin() + h)), R = sortedSums(vector<ll>(a.begin() + h, a.end()));
        assert(is_sorted(L.begin(), L.end()) && is_sorted(R.begin(), R.end()) && L.size() == 8 && R.size() == 16);
        for (ll T : {-20LL, 0LL, 1LL, 13LL, 29LL, 100LL}) {
            ll brute = LLONG_MAX;
            for (int m = 0; m < (1 << a.size()); ++m) { ll s = 0; for (size_t i = 0; i < a.size(); ++i) if (m >> i & 1) s += a[i]; brute = min(brute, llabs(s - T)); }
            assert(closestPair(L, R, T) == brute);
        }
    }
    cout << "snippets ok\n";
}
