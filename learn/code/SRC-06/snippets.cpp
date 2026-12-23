// Snippets for SRC-06 (two pointers, deeper). Every region is shown in an article; main() checks them.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region longest-template]
// Longest good window, for a property that stays true when elements are removed from either end.
//   add(r) / drop(l) update the window state; bad() says whether the current window is not good.
template <class Add, class Drop, class Bad>
int longestGoodWindow(int n, Add add, Drop drop, Bad bad) {
    int best = 0, l = 0;
    for (int r = 0; r < n; ++r) {
        add(r);
        while (l <= r && bad()) drop(l++);       // shrink until the window is good again (possibly empty)
        best = max(best, r - l + 1);
    }
    return best;
}
// [endregion]

// [region shortest-template]
// Shortest good window, for a property that stays true when elements are added to either end.
// Returns n + 1 when no window is good.
template <class Add, class Drop, class Good>
int shortestGoodWindow(int n, Add add, Drop drop, Good good) {
    int best = n + 1, l = 0;
    for (int r = 0; r < n; ++r) {
        add(r);
        while (l <= r && good()) {               // good: record it, then see whether a shorter one still works
            best = min(best, r - l + 1);
            drop(l++);
        }
    }
    return best;
}
// [endregion]

// [region left-ends]
// For each right end r, the smallest l such that a[l..r] has a sum of at most S (a_i >= 0); l may be r + 1 (empty).
// The two-pointer sweep computes all of them in O(n), and the list never goes down.
vector<int> leftEnds(const vector<ll>& a, ll S) {
    int n = (int)a.size();
    vector<int> left(n);
    ll sum = 0;
    int l = 0;
    for (int r = 0; r < n; ++r) {
        sum += a[r];
        while (sum > S) sum -= a[l++];           // l <= r + 1 here because sum of an empty window is 0 <= S
        left[r] = l;
    }
    return left;
}
// [endregion]

// [region find-sum]
// The textbook problem: positive numbers, is there a segment with sum exactly x? Returns {l, r} (inclusive) or {-1, -1}.
pair<int, int> findSegmentWithSum(const vector<ll>& a, ll x) {
    int n = (int)a.size(), r = 0;                // the window is a[l .. r-1]
    ll sum = 0;
    for (int l = 0; l < n; ++l) {
        while (r < n && sum < x) sum += a[r++];  // the right pointer moves while the sum is still too small
        if (sum == x) return {l, r - 1};
        sum -= a[l];                             // the left pointer moves one step
    }
    return {-1, -1};
}
// [endregion]

// [region count-moves]
// The same sweep as leftEnds, counting every pointer step. Each pointer only moves right, so the total is at most 2n.
struct Moves { long long leftSteps = 0, rightSteps = 0; };
Moves sweepMoves(const vector<ll>& a, ll S) {
    Moves m;
    ll sum = 0;
    int l = 0;
    for (int r = 0; r < (int)a.size(); ++r) {
        sum += a[r];
        ++m.rightSteps;
        while (sum > S) { sum -= a[l++]; ++m.leftSteps; }
    }
    return m;
}
// [endregion]

int main() {
    mt19937_64 rng(2468);

    // longest-template: at most k zeros (shrinking keeps it true), against counting every segment
    for (int t = 0; t < 400; ++t) {
        int n = 1 + rng() % 16, k = rng() % 4;
        string s;
        for (int i = 0; i < n; ++i) s += rng() % 2 ? '1' : '0';
        int zeros = 0;
        int got = longestGoodWindow(n, [&](int r) { zeros += s[r] == '0'; }, [&](int l) { zeros -= s[l] == '0'; }, [&] { return zeros > k; });
        int want = 0;
        for (int l = 0; l < n; ++l) for (int r = l; r < n; ++r) {
            int z = 0;
            for (int i = l; i <= r; ++i) z += s[i] == '0';
            if (z <= k) want = max(want, r - l + 1);
        }
        assert(got == want);
    }

    // shortest-template: sum at least S with non-negative numbers (growing keeps it true)
    for (int t = 0; t < 400; ++t) {
        int n = 1 + rng() % 14;
        vector<ll> a(n);
        for (ll& v : a) v = rng() % 7;
        ll S = 1 + rng() % 25, sum = 0;
        int got = shortestGoodWindow(n, [&](int r) { sum += a[r]; }, [&](int l) { sum -= a[l]; }, [&] { return sum >= S; });
        int want = n + 1;
        for (int l = 0; l < n; ++l) { ll s = 0; for (int r = l; r < n; ++r) { s += a[r]; if (s >= S) { want = min(want, r - l + 1); break; } } }
        assert(got == want);
    }

    // left-ends: matches the definition and never decreases
    for (int t = 0; t < 400; ++t) {
        int n = 1 + rng() % 14;
        vector<ll> a(n);
        for (ll& v : a) v = rng() % 8;
        ll S = rng() % 20;
        auto left = leftEnds(a, S);
        for (int r = 0; r < n; ++r) {
            int want = r + 1;
            for (int l = 0; l <= r; ++l) { ll s = 0; for (int i = l; i <= r; ++i) s += a[i]; if (s <= S) { want = l; break; } }
            assert(left[r] == want);
            if (r > 0) assert(left[r] >= left[r - 1]);
        }
    }

    // the book's example: 1 3 2 5 1 1 2 3 with x = 8 has the segment 2 5 1 at positions 2..4
    {
        vector<ll> a = {1, 3, 2, 5, 1, 1, 2, 3};
        assert(findSegmentWithSum(a, 8) == make_pair(2, 4));
        assert(findSegmentWithSum(a, 100) == make_pair(-1, -1));
    }
    for (int t = 0; t < 400; ++t) {
        int n = 1 + rng() % 12;
        vector<ll> a(n);
        for (ll& v : a) v = 1 + rng() % 6;
        ll x = 1 + rng() % 25;
        auto got = findSegmentWithSum(a, x);
        bool exists = false;
        for (int l = 0; l < n && !exists; ++l) { ll s = 0; for (int r = l; r < n; ++r) { s += a[r]; if (s == x) exists = true; } }
        if (!exists) assert(got.first == -1);
        else {
            assert(got.first >= 0);
            ll s = 0;
            for (int i = got.first; i <= got.second; ++i) s += a[i];
            assert(s == x);
        }
    }

    // count-moves: never more than n steps for each pointer
    for (int t = 0; t < 400; ++t) {
        int n = 1 + rng() % 30;
        vector<ll> a(n);
        for (ll& v : a) v = rng() % 10;
        Moves m = sweepMoves(a, rng() % 30);
        assert(m.rightSteps == n && m.leftSteps <= n);
    }
    cout << "snippets ok\n";
}
