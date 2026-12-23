// DS-02.04: the best stretch of consecutive values (Kadane's scan) and one extension.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region best-stretch]
// Best sum of a non-empty stretch. "ending" is the best stretch that must end at the current position.
// If the stretch ending before us is negative, it only hurts: drop it and start fresh at a[i].
ll bestStretch(const vector<ll>& a) {
    ll ending = a[0], best = a[0];
    for (size_t i = 1; i < a.size(); ++i) {
        ending = max(a[i], ending + a[i]);
        best = max(best, ending);
    }
    return best;
}
// [endregion]

// [region with-positions]
// The same scan, remembering where the best stretch starts and ends (the leftmost one on a tie).
struct Stretch { ll sum; int from, to; };           // inclusive positions
Stretch bestStretchAt(const vector<ll>& a) {
    Stretch best{a[0], 0, 0};
    ll ending = a[0];
    int start = 0;
    for (int i = 1; i < (int)a.size(); ++i) {
        if (ending < 0) { ending = a[i]; start = i; }    // restart: the stretch so far is a loss
        else ending += a[i];
        if (ending > best.sum) best = {ending, start, i};
    }
    return best;
}
// [endregion]

// [region prefix-view]
// The same answer from prefix sums: the best stretch ending at r is P[r + 1] minus the smallest earlier prefix.
ll bestByPrefix(const vector<ll>& a) {
    ll P = 0, smallestBefore = 0, best = LLONG_MIN;
    for (ll x : a) {
        P += x;
        best = max(best, P - smallestBefore);        // smallestBefore is the minimum of P[0..i], with P[0] = 0
        smallestBefore = min(smallestBefore, P);
    }
    return best;
}
// [endregion]

// [region one-removal]
// Best non-empty stretch if at most one value may be deleted from inside it (at least one value must stay).
// keep = best stretch ending here with nothing deleted. skip = best ending here with one value deleted.
ll bestWithOneRemoval(const vector<ll>& a) {
    ll keep = a[0], skip = LLONG_MIN, best = a[0];
    for (size_t i = 1; i < a.size(); ++i) {
        ll newSkip = skip == LLONG_MIN ? keep : max(keep, skip + a[i]);   // delete a[i] (keep is the stretch before), or add a[i] to one that has a deletion
        ll newKeep = max(a[i], keep + a[i]);
        keep = newKeep;
        skip = newSkip;
        best = max({best, keep, skip});
    }
    return best;
}
// [endregion]

int main() {
    vector<ll> a = {2, -4, 3, 5, -1, 4, -7, 1};
    ll ending = a[0];
    cout << "| i | a[i] | best stretch ending at i | best so far |\n|---:|---:|---:|---:|\n";
    ll best = a[0];
    cout << "| 0 | " << a[0] << " | " << ending << " | " << best << " |\n";
    for (size_t i = 1; i < a.size(); ++i) {
        ending = max(a[i], ending + a[i]);
        best = max(best, ending);
        cout << "| " << i << " | " << a[i] << " | " << ending << " | " << best << " |\n";
    }
    cout << "\n";
    assert(bestStretch(a) == 11 && best == 11);
    Stretch s = bestStretchAt(a);
    assert(s.sum == 11 && s.from == 2 && s.to == 5);
    cout << "Best stretch: positions " << s.from << " to " << s.to << " with sum " << s.sum << ".\n\n";
    assert(bestStretch({-4, -2, -7}) == -2);
    Stretch neg = bestStretchAt({-4, -2, -7});
    assert(neg.sum == -2 && neg.from == 1 && neg.to == 1);
    assert(bestByPrefix({-4, -2, -7}) == -2 && bestByPrefix(a) == 11);

    mt19937_64 rng(41);
    for (int t = 0; t < 2000; ++t) {
        int n = 1 + rng() % 12;
        vector<ll> b(n);
        for (ll& x : b) x = (ll)(rng() % 21) - 10;
        ll slow = LLONG_MIN, slowWith = LLONG_MIN;
        Stretch slowAt{LLONG_MIN, 0, 0};
        for (int l = 0; l < n; ++l) {
            ll sum = 0, smallest = LLONG_MAX;
            for (int r = l; r < n; ++r) {
                sum += b[r];
                smallest = min(smallest, b[r]);
                slow = max(slow, sum);
                if (sum > slowAt.sum) slowAt = {sum, l, r};      // leftmost start, then shortest end, among equal sums
                slowWith = max(slowWith, sum);
                if (r > l) slowWith = max(slowWith, sum - smallest);   // delete the smallest of at least two values
            }
        }
        assert(bestStretch(b) == slow && bestByPrefix(b) == slow);
        Stretch got = bestStretchAt(b);
        assert(got.sum == slowAt.sum && got.from == slowAt.from && got.to == slowAt.to);
        assert(bestWithOneRemoval(b) == slowWith);
    }
    cout << "The scan, the prefix view and the one-removal version matched slow loops on 2000 random arrays.\n\n";

    vector<ll> c = {3, -9, 4, 1, -2, 6, -8, 5};
    cout << "| array | best stretch | best with one deletion |\n|---|---:|---:|\n";
    for (auto& v : vector<vector<ll>>{a, c, {5, -100, 5}, {-3, -1, -2}, {7}}) {
        cout << "| ";
        for (size_t i = 0; i < v.size(); ++i) cout << (i ? " " : "") << v[i];
        cout << " | " << bestStretch(v) << " | " << bestWithOneRemoval(v) << " |\n";
    }
    assert(bestWithOneRemoval({5, -100, 5}) == 10);
    assert(bestWithOneRemoval({-3, -1, -2}) == -1);
    assert(bestWithOneRemoval(c) == 14 && bestStretch(c) == 9);
    cout << "\n";
    ll big = 1000000000LL;
    vector<ll> huge(200000, big);
    cout << "For 200000 values of 10^9 the best stretch is " << bestStretch(huge) << ", so the sums need long long.\n";
    assert(bestStretch(huge) == 200000LL * big);
}
